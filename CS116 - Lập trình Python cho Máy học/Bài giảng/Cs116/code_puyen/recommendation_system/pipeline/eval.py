
import polars as pl
import pandas as pd
import numpy as np
import pickle
from tqdm import tqdm
import gc
import os
import math

def evaluate(df_final, k=10, gt_path="data/final_groundtruth.pkl", history_path="data/table/purchase_data.parquet", filter_history=True):
    mode_name = "New Product Discovery (Strict: No Repeat Items)" if filter_history else "Standard (Repeat Included)"
    print(f"\n>>> EVALUATION ({mode_name} Mode) @ K={k}")
    
    # --------------------------------------------------------------------------
    # BƯỚC 1: LOAD HISTORY (ĐỂ LỌC BỎ MÓN CŨ KHỎI GROUND TRUTH)
    # --------------------------------------------------------------------------
    hist_dict = {}
    if filter_history:
        print(">> Loading Training History (to filter re-purchases in Discovery Mode)...")
        try:
            if os.path.exists(history_path):
                df_hist = pl.scan_parquet(history_path).select([
                    pl.col("customer_id").cast(pl.String),
                    pl.col("item_id").cast(pl.String).str.strip_chars()
                ])
                hist_agg = (
                    df_hist.group_by("customer_id")
                    .agg(pl.col("item_id"))
                    .collect()
                )
                uids = hist_agg["customer_id"].to_list()
                items_list = hist_agg["item_id"].to_list()
                hist_dict = {u: set(i) for u, i in zip(uids, items_list)}
                print(f"   -> Loaded History for {len(hist_dict)} users.")
                del df_hist, hist_agg, uids, items_list
                gc.collect()
            else:
                print(f"⚠️ Warning: History file {history_path} not found.")
        except Exception as e:
            print(f"❌ Error loading history: {e}")
    else:
        print(">> Standard Mode: Evaluating all target items (including repurchases). Skipping history load.")
    # --------------------------------------------------------------------------
    # BƯỚC 2: CHUẨN BỊ PREDICTIONS
    # --------------------------------------------------------------------------
    print(">> Aggregating predictions...")
    preds_lf = (
        df_final.lazy()
        .sort(["customer_id", "pred_score"], descending=[False, True])
        .group_by("customer_id")
        .agg(pl.col("item_id").cast(pl.String).head(k).alias("pred_items"))
    )
    
    # --------------------------------------------------------------------------
    # BƯỚC 3: LOAD GROUND TRUTH (FIXED & OPTIMIZED)
    # --------------------------------------------------------------------------
    print(">> Loading Ground Truth (Direct Pandas -> Polars)...")
    try:
        # Load trực tiếp file pickle (đang là pandas DataFrame)
        pd_gt = pd.read_pickle(gt_path)
        
        # Đổi tên cột 'item_id' trong GT thành 'gt_items' để tránh trùng tên khi join
        if "item_id" in pd_gt.columns:
            pd_gt.rename(columns={"item_id": "gt_items"}, inplace=True)
            
        # Convert thẳng sang Polars (cực nhanh, zero-copy nếu có thể)
        df_gt = pl.from_pandas(pd_gt)
        
        # Xóa biến pandas ngay lập tức để giải phóng RAM
        del pd_gt
        gc.collect()

    except Exception as e:
        print(f"❌ Error loading GT: {e}")
        return {}

    # Kiểm tra xem có dữ liệu không
    if df_gt.height == 0: return {}

    # Đồng bộ Schema ID với df_final (ép kiểu customer_id cho khớp)
    pred_schema_id = df_final.schema["customer_id"]
    if df_gt.schema["customer_id"] != pred_schema_id:
        df_gt = df_gt.with_columns(pl.col("customer_id").cast(pred_schema_id))
    # --------------------------------------------------------------------------
    # BƯỚC 4: JOIN DATA
    # --------------------------------------------------------------------------
    print(">> Joining Predictions with Ground Truth...")
    merged_df = preds_lf.join(df_gt.lazy(), on="customer_id", how="inner").collect()
    
    n_users_matched = merged_df.height
    if n_users_matched == 0:
        print("⚠️ Không có user nào trùng khớp!")
        return {"precision": 0, "recall": 0, "ndcg": 0}

    # --------------------------------------------------------------------------
    # BƯỚC 5: TÍNH METRICS (CÓ LỌC HISTORY)
    # --------------------------------------------------------------------------
    print("   -> Calculating metrics (Logic: Only evaluate on NEW items)...")
    
    total_precision = 0.0
    total_recall = 0.0
    total_ndcg = 0.0
    
    valid_users_count = 0 # Đếm số user thực sự mua món mới
    
    # Cache IDCG
    idcg_table = {}
    for n_rel in range(1, k + 1):
        idcg_table[n_rel] = sum(1.0 / math.log2(i + 2) for i in range(n_rel))
    
    # Cần lấy cả customer_id để tra cứu history
    rows_iter = merged_df.select(["customer_id", "pred_items", "gt_items"]).iter_rows()
    
    for uid, pred_items, gt_items in tqdm(rows_iter, total=n_users_matched, desc="Scoring"):
        if not gt_items: continue
        
        # 1. Lấy Ground Truth thô
        gt_set_raw = set(gt_items)
        
        # 2. Lấy History Items của user này
        # (Lưu ý: uid từ merged_df đang ở dạng đúng của pred_schema, cần cast về str để tra dict nếu dict key là str)
        hist_items = hist_dict.get(str(uid), set())
        
        # 3. Lọc History (nếu bật Discovery mode) hoặc Giữ nguyên (Standard mode)
        if filter_history:
            target_set = gt_set_raw - hist_items
            if not target_set:
                continue
        else:
            target_set = gt_set_raw
            if not target_set:
                continue
            
        valid_users_count += 1
            
        hits = 0
        dcg = 0.0
        
        # 4. Tính toán Metrics trên tập target_set
        for i, item in enumerate(pred_items):
            if item in target_set:
                hits += 1
                dcg += 1.0 / math.log2(i + 2)
        
        total_precision += (hits / k)
        total_recall += (hits / len(target_set))
        
        ideal_num = min(len(target_set), k)
        if ideal_num > 0:
            idcg = idcg_table.get(ideal_num, 0.0)
            if idcg > 0:
                total_ndcg += (dcg / idcg)
    # Clean up
    del merged_df
    gc.collect()

    if valid_users_count == 0:
        print("⚠️ Warning: No users bought NEW items in the test set.")
        return {"precision": 0, "recall": 0, "ndcg": 0}

    avg_prec = total_precision / valid_users_count
    avg_recall = total_recall / valid_users_count
    avg_ndcg = total_ndcg / valid_users_count
    
    mode_title = "NEW PRODUCT DISCOVERY" if filter_history else "STANDARD RECSYS (REPEAT + NEW)"
    print("-" * 60)
    print(f"📊 REPORT @ K={k} — {mode_title}")
    print(f"   (Evaluated on {valid_users_count:,} users)")
    print("-" * 60)
    print(f"   - Precision@{k}: {avg_prec:.4%} ({avg_prec*100:.2f}%)")
    print(f"   - Recall@{k}:    {avg_recall:.4%} ({avg_recall*100:.2f}%)")
    print(f"   - NDCG@{k}:      {avg_ndcg:.4%} ({avg_ndcg*100:.2f}%)")
    print("-" * 60)
    return {"precision": avg_prec, "recall": avg_recall, "ndcg": avg_ndcg}