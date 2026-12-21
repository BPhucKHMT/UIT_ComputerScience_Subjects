"""
Versioned Pipeline Runner (v2) - Strict New Product Discovery & Lifecycle Modeling.
Guarantees:
1. Zero overwriting of historical artifacts (all paths suffixed with _v2).
2. Zero data leakage (strict 2024 history exclusion, novel validation training).
3. Memory-safe execution on 24GB RAM using Polars streaming & chunking.
"""

import os
import sys
import argparse
import pickle
import json
import time
import shutil
import warnings
import numpy as np
import pandas as pd
import polars as pl
from tqdm import tqdm

from pipeline.config import load_config
import pipeline.candidate_version4 as gc_module
import pipeline.features as feat
import pipeline.reranking as rank
import pipeline.eval as eval_module

warnings.filterwarnings("ignore")

def run_pipeline(target_mode: str = "ground_truth", max_users: int = None):
    print("=" * 80)
    print("🚀 PIPELINE V2: STRICT NEW PRODUCT DISCOVERY & LIFECYCLE MODELING")
    print(f"   • Target Mode: {target_mode}")
    print("   • Artifact Version: _v2 (Zero Overwrite Guarantee)")
    print("=" * 80)
    t_global_start = time.time()

    # -------------------------------------------------------------------------
    # 0. DIRECTORY & CONFIG INITIALIZATION
    # -------------------------------------------------------------------------
    cfg = load_config("configs/params.json")
    queries = cfg.create_query_string()

    # Explicit v2 paths (Never touch v1 artifacts!)
    s1_cand_path = "artifacts/predictions/candidates_stage1_v2.parquet"
    model_path = "artifacts/models/lgbm_model_v2.pkl"
    train_cache_dir = "artifacts/cache/temp_features_train_v2"
    inference_dir = "artifacts/cache/temp_features_inference_v2"
    top10_dir = "artifacts/cache/temp_top10_chunks_v2"
    final_sub_path = "artifacts/predictions/final_submission_v2.parquet"
    result_json_path = "artifacts/results/result_v2.json"
    evaluation_json_path = "artifacts/metrics/evaluation_v2.json"

    for d in [
        "artifacts/predictions",
        "artifacts/models",
        "artifacts/results",
        "artifacts/metrics",
        "artifacts/cache",
    ]:
        os.makedirs(d, exist_ok=True)

    # -------------------------------------------------------------------------
    # 1. LAZY DATA SCANNING & PREPROCESSING
    # -------------------------------------------------------------------------
    root_dir = "data/table/"
    if not os.path.exists(root_dir):
        raise FileNotFoundError(f"Missing data directory: {root_dir}")

    print("\n[Stage 0] Scanning tables lazily...")
    item_lf = pl.scan_parquet(os.path.join(root_dir, "item_data.parquet"))
    user_lf = pl.scan_parquet(os.path.join(root_dir, "user_data.parquet"))
    raw_trans_lf = pl.scan_parquet(os.path.join(root_dir, "purchase_data.parquet"))

    trans_processed = (
        raw_trans_lf
        .with_columns(pl.date("created_year", "created_month", "created_day").alias("created_date"))
        .drop_nulls(subset=["customer_id"])
    )

    # Target users selection
    if target_mode == "ground_truth":
        gt_path = "data/final_groundtruth.pkl"
        if os.path.exists(gt_path):
            pd_gt = pd.read_pickle(gt_path)
            gt_uids = pd_gt["customer_id"].astype(int).unique().tolist()
            if max_users:
                gt_uids = gt_uids[:max_users]
            target_uids_df = pl.DataFrame({"customer_id": gt_uids}, schema={"customer_id": pl.Int64})
            print(f"   -> Targeting {len(gt_uids):,} Ground Truth evaluation users.")
            trans_processed = trans_processed.join(target_uids_df.lazy(), on="customer_id", how="inner")
        else:
            print("   ⚠️ final_groundtruth.pkl not found. Targeting all transaction users.")
    elif max_users:
        sample_uids = (
            trans_processed.select("customer_id")
            .unique()
            .head(max_users)
            .collect()["customer_id"]
            .to_list()
        )
        sample_df = pl.DataFrame({"customer_id": sample_uids}, schema={"customer_id": pl.Int64})
        print(f"   -> Targeting sample of {len(sample_uids):,} users.")
        trans_processed = trans_processed.join(sample_df.lazy(), on="customer_id", how="inner")

    # -------------------------------------------------------------------------
    # 2. STAGE 1: CANDIDATE RETRIEVAL (STRICT ZERO LEAKAGE)
    # -------------------------------------------------------------------------
    print("\n" + "=" * 60)
    print("STAGE 1: CANDIDATE GENERATION (V2)")
    print("=" * 60)
    
    if os.path.exists(s1_cand_path):
        print(f"✅ Found existing v2 candidates: {s1_cand_path}")
        df_candidates = pl.read_parquet(s1_cand_path)
        print(f"   -> Loaded {df_candidates.height:,} candidates for {df_candidates.select('customer_id').n_unique():,} users.")
    else:
        print(">> Generating clean v2 candidates (Strict 2024 exclusion + Category discovery)...")
        # Strict 2024 history filter
        q_all_hist = f'"created_date" >= date(\'2024-01-01\') AND "created_date" <= date(\'{queries["val_raw_date"]}\')'
        
        df_candidates = gc_module.get_candidates(
            transaction_lf=trans_processed,
            item_lf=item_lf,
            q_hist=queries["history"],
            q_val=queries["val"],
            q_all_hist=q_all_hist,
            total_target=100,
            use_diversity=True,
            filter_active_only=True,
            include_repeat=False, # Strictly NO repeat items
        )
        df_candidates.write_parquet(s1_cand_path)
        print(f"✅ Saved clean candidates to: {s1_cand_path}")

    # -------------------------------------------------------------------------
    # 3. STAGE 2: FEATURE ENGINEERING & MODEL TRAINING
    # -------------------------------------------------------------------------
    print("\n" + "=" * 60)
    print("STAGE 2: TRAINING MODEL (V2)")
    print("=" * 60)

    feature_cols = [
        "candidate_score",
        "candidate_rank",
        "user_brand_count",
        "brand_match",
        "user_cat_count",
        "cat_match",
        "inferred_baby_age",
        "age_diff_months",
        "age_match",
        "item_pop_log",
    ]

    if os.path.exists(model_path):
        print(f"✅ Found existing v2 model: {model_path}")
        with open(model_path, "rb") as f:
            model = pickle.load(f)
    else:
        print(">> Training new LightGBM Ranker with 10 Personalized Discovery Features...")
        # Positive sampling strictly on NOVEL validation items (zero repeat leak)
        pos_df, val_cust_ids = rank.positive_sampling(
            trans_processed,
            queries["val"],
            q_hist=queries["history"],
        )

        stage2_cfg = {
            "n_neg": 15,
            "top_n": 100,
            "alpha": 0.001,
            "model_name": "LightGBM_v2",
            "session_window": 1,
            "min_coo": 1,
        }

        print("   -> Sampling hard negatives from candidate pool...")
        target_candidates = df_candidates.filter(pl.col("customer_id").is_in(val_cust_ids))
        neg_df = rank.negative_sampling(target_candidates, pos_df, stage2_cfg)

        target_user_type = pos_df.schema["customer_id"]
        target_item_type = pos_df.schema["item_id"]
        target_target_type = pos_df.schema["target"]

        neg_df = neg_df.select([
            pl.col("customer_id").cast(target_user_type),
            pl.col("item_id").cast(target_item_type),
            pl.col("target").cast(target_target_type),
        ])
        df_train_raw = pl.concat([pos_df, neg_df])

        if os.path.exists(train_cache_dir):
            shutil.rmtree(train_cache_dir)
        os.makedirs(train_cache_dir, exist_ok=True)

        print("   -> Extracting features for training pairs...")
        df_train_features_lazy = feat.generate_features(
            candidates_df=df_train_raw,
            transaction_lf=trans_processed,
            item_lf=item_lf,
            queries=queries,
            cfg=cfg,
            feature_cols=feature_cols,
            user_lf=user_lf,
            cache_dir=train_cache_dir,
        )
        df_train_features = df_train_features_lazy.collect()
        if df_train_features.height > 500_000:
            df_train_features = df_train_features.sample(n=500_000, seed=42)

        model = rank.train_model(df_train_features, feature_cols, stage2_cfg["model_name"], stage2_cfg)
        with open(model_path, "wb") as f:
            pickle.dump(model, f)
        print(f"✅ Saved v2 model to: {model_path}")

        del df_train_features, df_train_raw
        if os.path.exists(train_cache_dir):
            shutil.rmtree(train_cache_dir)

    # -------------------------------------------------------------------------
    # 4. STAGE 3: BATCH INFERENCE & BRAND DIVERSITY DEDUPLICATION
    # -------------------------------------------------------------------------
    print("\n" + "=" * 60)
    print("STAGE 3: BATCH INFERENCE & BRAND DIVERSITY (V2)")
    print("=" * 60)

    if os.path.exists(inference_dir):
        shutil.rmtree(inference_dir)
    os.makedirs(inference_dir, exist_ok=True)

    print(">> Generating scored inference features in chunks...")
    _ = feat.generate_features(
        candidates_df=df_candidates,
        transaction_lf=trans_processed,
        item_lf=item_lf,
        queries=queries,
        cfg=cfg,
        model=model,
        feature_cols=feature_cols,
        user_lf=user_lf,
        cache_dir=inference_dir,
    )

    if os.path.exists(top10_dir):
        shutil.rmtree(top10_dir)
    os.makedirs(top10_dir, exist_ok=True)

    pred_files = [
        os.path.join(inference_dir, f)
        for f in os.listdir(inference_dir)
        if f.endswith(".parquet") and f != "_SUCCESS"
    ]

    sample_schema = pl.read_parquet_schema(pred_files[0]).names() if pred_files else []
    cols_needed = ["customer_id", "item_id", "pred_score"]
    if "brand" in sample_schema:
        cols_needed.append("brand")

    SCORE_THRESHOLD = -999999.0

    print(">> Ranking & applying Brand Diversity Deduplication (max 2/brand)...")
    for i, fpath in enumerate(tqdm(pred_files, desc="Batch Ranking")):
        try:
            df_chunk = pl.read_parquet(fpath, columns=cols_needed)
            sort_expr = df_chunk.filter(pl.col("pred_score") >= SCORE_THRESHOLD).sort(
                ["customer_id", "pred_score"], descending=[False, True]
            )
            if "brand" in df_chunk.columns:
                sort_expr = sort_expr.filter(
                    (pl.col("brand") == "unknown") |
                    (pl.int_range(0, pl.len()).over(["customer_id", "brand"]) < 2)
                )

            df_chunk_top = (
                sort_expr.group_by("customer_id")
                .head(10)
                .select(["customer_id", "item_id", "pred_score"])
            )
            if df_chunk_top.height > 0:
                df_chunk_top.write_parquet(f"{top10_dir}/top10_part_{i}.parquet")
            del df_chunk, df_chunk_top
        except Exception as e:
            print(f"⚠️ Error reading chunk {fpath}: {e}")

    print(">> Final merging top 10 predictions...")
    try:
        df_final = (
            pl.scan_parquet(f"{top10_dir}/*.parquet")
            .sort(["customer_id", "pred_score"], descending=[False, True])
            .group_by("customer_id")
            .head(10)
            .collect()
        )
    except Exception as e:
        print(f"⚠️ Merge fallback: {e}")
        df_final = pl.DataFrame(
            {"customer_id": [], "item_id": [], "pred_score": []},
            schema={"customer_id": pl.Int64, "item_id": pl.String, "pred_score": pl.Float32},
        )

    if os.path.exists(top10_dir):
        shutil.rmtree(top10_dir)

    df_final.write_parquet(final_sub_path)
    print(f"✅ Saved v2 final submission to: {final_sub_path} ({df_final.height:,} rows)")

    # Export JSON
    print(f">> Exporting v2 JSON to {result_json_path}...")
    try:
        df_grouped = (
            df_final.sort(["customer_id", "pred_score"], descending=[False, True])
            .group_by("customer_id", maintain_order=True)
            .agg(pl.col("item_id"))
        )
        with open(result_json_path, "w", encoding="utf-8") as f:
            f.write("{")
            first = True
            for cust_id, items in tqdm(df_grouped.iter_rows(), total=df_grouped.height, desc="Writing JSON"):
                if not first: f.write(",")
                else: first = False
                f.write(f'"{cust_id}":{json.dumps(list(items))}')
            f.write("}")
        print(f"✅ Exported JSON successfully.")
    except Exception as e:
        print(f"⚠️ Error writing JSON: {e}")

    # -------------------------------------------------------------------------
    # 5. STAGE 4: STRICT DISCOVERY EVALUATION
    # -------------------------------------------------------------------------
    print("\n" + "=" * 60)
    print("STAGE 4: EVALUATION AGAINST GROUND TRUTH (V2)")
    print("=" * 60)
    gt_path = "data/final_groundtruth.pkl"
    eval_receipt = {}
    if os.path.exists(gt_path):
        print(">> Running Strict New Product Discovery Evaluation...")
        eval_receipt = eval_module.evaluate(
            df_final=df_final,
            k=10,
            gt_path=gt_path,
            history_path=os.path.join(root_dir, "purchase_data.parquet"),
            filter_history=True, # Strictly exclude 2024 purchases
        )
        eval_receipt["target_mode"] = target_mode
        eval_receipt["execution_time_seconds"] = round(time.time() - t_global_start, 2)
        with open(evaluation_json_path, "w", encoding="utf-8") as f:
            json.dump(eval_receipt, f, indent=2)
        print(f"✅ Saved evaluation receipt to: {evaluation_json_path}")

    total_duration = time.time() - t_global_start
    print("\n" + "=" * 80)
    print(f"🎉 PIPELINE V2 COMPLETED SUCCESSFULLY IN {total_duration:.2f} SECONDS")
    print(f"   • Candidates: {s1_cand_path}")
    print(f"   • Model:      {model_path}")
    print(f"   • Submission: {final_sub_path}")
    print(f"   • Evaluation: {evaluation_json_path}")
    print("=" * 80)
    return eval_receipt

if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Run Pipeline V2 with distinct versioning")
    parser.add_argument(
        "--target-mode",
        type=str,
        choices=["ground_truth", "all"],
        default="ground_truth",
        help="Target customer subset: ground_truth (644k evaluation users) or all (2.5M)",
    )
    parser.add_argument("--max-users", type=int, default=None, help="Optional max users limit for smoke test")
    args = parser.parse_args()

    run_pipeline(target_mode=args.target_mode, max_users=args.max_users)
