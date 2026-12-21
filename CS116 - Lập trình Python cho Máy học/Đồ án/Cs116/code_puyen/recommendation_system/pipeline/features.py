import polars as pl
import pandas as pd
import numpy as np
from tqdm import tqdm
import warnings
import gc
import os
import shutil
import datetime
from gensim.models import Word2Vec
from sklearn.metrics.pairwise import cosine_similarity

# Thử import logic tối ưu từ reranking_lasso
try:
    from pipeline.reranking import get_prediction_expr
except ImportError:
    try:
        from reranking import get_prediction_expr
    except ImportError:
        get_prediction_expr = None

warnings.filterwarnings('ignore')

# --- 1. PREPARE LOOKUP TABLES (FULL + TIME FEATURES) ---
def prepare_lookup_tables(transaction_lf, item_lf, q_hist, cfg, user_lf=None):
    print(">> Preparing Lookup Tables (Vectorized)...")

    print(">> Preparing Lookup Tables (Advanced)...")
    
    # 1. Base Filter
    hist_lf = transaction_lf.filter(pl.sql_expr(q_hist))
    
    # Xác định ngày cuối cùng trong tập train (Anchor Date)
    anchor_date = hist_lf.select(pl.col("created_date").max()).collect().item()
    print(f"   -> Anchor Date for Trends: {anchor_date}")

    # =========================================================
    # 🔥 [NEW] 1. TREND FEATURES (7D, 30D) - COMMENTED FOR SPEED
    # =========================================================
    # print("   -> Computing Short-term Trends...")
    # trend_lf = hist_lf.filter(pl.col("created_date") >= (anchor_date - datetime.timedelta(days=30)))
    # item_trends = (
    #     trend_lf
    #     .group_by("item_id")
    #     .agg([
    #         pl.col("created_date").filter(pl.col("created_date") >= (anchor_date - datetime.timedelta(days=7))).len().alias("trend_7d"),
    #         pl.col("created_date").len().alias("trend_30d")
    #     ])
    #     .collect()
    # )
    item_trends = pl.DataFrame({"item_id": [], "trend_7d": [], "trend_30d": []}).cast({"item_id": pl.Utf8, "trend_7d": pl.Int64, "trend_30d": pl.Int64})

    # =========================================================
    # 🔥 [NEW] 2. ITEM RELATIVE PRICE (Z-Score) - COMMENTED FOR SPEED
    # =========================================================
    # print("   -> Computing Price Z-Score per Category...")
    df_price_stats = None
    # if item_lf is not None:
    #     item_schema = item_lf.collect_schema().names()
    #     price_col = "price" if "price" in item_schema else "current_price"
    #     cat_price_stats = (
    #         item_lf
    #         .group_by("category_l3")
    #         .agg([
    #             pl.col(price_col).mean().alias("cat_avg_price"),
    #             pl.col(price_col).std().fill_null(1).alias("cat_std_price")
    #         ])
    #     )
    #     df_price_stats = (
    #         item_lf
    #         .join(cat_price_stats, on="category_l3")
    #         .select([
    #             pl.col("item_id"),
    #             ((pl.col(price_col) - pl.col("cat_avg_price")) / (pl.col("cat_std_price") + 0.01)).alias("price_zscore")
    #         ])
    #         .collect()
    #     )

    # =========================================================
    # 🔥 [NEW] 3. REPURCHASE RATE - COMMENTED FOR SPEED
    # =========================================================
    # print("   -> Computing Item Repurchase Rate...")
    # item_repurchase = (
    #     hist_lf
    #     .group_by(["item_id", "customer_id"])
    #     .len()
    #     .filter(pl.col("len") > 1)
    #     .group_by("item_id")
    #     .agg(pl.len().alias("repurchase_user_count"))
    #     .join(
    #         hist_lf.group_by("item_id").agg(pl.n_unique("customer_id").alias("total_unique_users")),
    #         on="item_id"
    #     )
    #     .select([
    #         pl.col("item_id"),
    #         (pl.col("repurchase_user_count") / pl.col("total_unique_users")).alias("item_repurchase_rate")
    #     ])
    #     .collect()
    # )
    item_repurchase = pl.DataFrame({"item_id": [], "item_repurchase_rate": []}).cast({"item_id": pl.Utf8, "item_repurchase_rate": pl.Float64})
    
    # 1. Filter Data
    hist_lf = (
        transaction_lf
        .filter(pl.sql_expr(q_hist))
        .select(["customer_id", "item_id", "created_date"])
        .unique()
    )
    
    # [FEATURE 1] Global Popularity
    print("   -> Computing Global Item Popularity...")
    item_stats = hist_lf.group_by("item_id").agg(pl.len().alias("global_item_count"))
    df_item_stats = item_stats.collect()

    # 2. Lọc Spammer
    user_counts = hist_lf.group_by(["customer_id", "created_date"]).len().filter(pl.col("len") < 30)
    hist_clean = hist_lf.join(user_counts.select(["customer_id", "created_date"]), on=["customer_id", "created_date"], how="inner")

    # [FEATURE 2] User Spending Power
    print("   -> Computing User Spending Power...")
    user_spending = None
    item_prices = None
    if item_lf is not None:
        item_schema = item_lf.collect_schema().names()
        price_col = "price" if "price" in item_schema else ("current_price" if "current_price" in item_schema else None)
        if price_col:
            item_prices = item_lf.select([pl.col("item_id"), pl.col(price_col).cast(pl.Float32).alias("price")]).collect()
            user_spending = (
                hist_clean.join(item_prices.lazy(), on="item_id")
                .group_by("customer_id")
                .agg([pl.col("price").mean().alias("user_avg_spend")])
                .collect()
            )

    # [FEATURE 3 - MỚI] CATEGORY TIME CYCLES - COMMENTED FOR SPEED
    # print("   -> Computing Category Time Cycles (RAM Safe)...")
    cat_time_stats = None
    # if item_lf is not None:
    #     item_cats = item_lf.select(["item_id", "category_l3"]).unique().collect()
    #     cat_time_stats = (
    #         hist_clean
    #         .join(item_cats.lazy(), on="item_id", how="inner")
    #         .group_by(["customer_id", "category_l3"])
    #         .agg([
    #             pl.col("created_date").max().alias("last_cat3_date"),
    #             pl.len().alias("user_cat3_buy_count")
    #         ])
    #         .collect()
    #     )

    # 3. Item Co-occurrence - COMMENTED FOR SPEED
    # print("   -> Computing Item-Item co-occurrence...")
    # co_purchase = (
    #     hist_clean.lazy()
    #     .join(hist_clean.lazy(), on=["customer_id", "created_date"], suffix="_right")
    #     .filter(pl.col("item_id") != pl.col("item_id_right"))
    #     .group_by(["item_id", "item_id_right"])
    #     .agg(pl.len().alias("cooc_score"))
    #     .filter(pl.col("cooc_score") >= cfg.min_coo)
    # )
    # df_cooc = co_purchase.collect()
    # df_cooc_rev = df_cooc.select([pl.col("item_id_right").alias("item_id"), pl.col("item_id").alias("item_id_right"), pl.col("cooc_score")])
    # df_cooc = pl.concat([df_cooc, df_cooc_rev]).unique(subset=["item_id", "item_id_right"])
    df_cooc = pl.DataFrame({"item_id": [], "item_id_right": [], "cooc_score": []}).cast({"item_id": pl.Utf8, "item_id_right": pl.Utf8, "cooc_score": pl.Int64})

    # 4. Brand Co-occurrence - COMMENTED FOR SPEED
    # print("   -> Computing Brand-Brand co-occurrence...")
    df_brand_cooc = None
    # if item_lf is not None:
    #     item_brands = item_lf.select(["item_id", "brand"]).unique()
    #     hist_with_brand = hist_clean.join(item_brands, on="item_id")
    #     user_brand_unique = hist_with_brand.select(["customer_id", "brand"]).unique()
    #     brand_cooc_lazy = (
    #         user_brand_unique.lazy()
    #         .join(user_brand_unique.lazy(), on="customer_id", suffix="_right")
    #         .filter(pl.col("brand") != pl.col("brand_right"))
    #         .group_by(["brand", "brand_right"])
    #         .agg(pl.len().alias("brand_cooc_score"))
    #         .filter(pl.col("brand_cooc_score") >= 5)
    #     )
    #     df_brand_cooc = brand_cooc_lazy.collect()
    #     df_brand_cooc_rev = df_brand_cooc.select([pl.col("brand_right").alias("brand"), pl.col("brand").alias("brand_right"), pl.col("brand_cooc_score")])
    #     df_brand_cooc = pl.concat([df_brand_cooc, df_brand_cooc_rev]).unique(subset=["brand", "brand_right"])

    # 5. User History - COMMENTED FOR SPEED
    # print("   -> Preparing user history...")
    # df_hist_long = hist_clean.sort("created_date", descending=True).group_by("customer_id").head(30).select(["customer_id", "item_id"]).rename({"item_id": "hist_item_id"}).collect()
    df_hist_long = pl.DataFrame({"customer_id": [], "hist_item_id": []}).cast({"customer_id": pl.Int64, "hist_item_id": pl.Utf8})

    # 6. User Profile - COMMENTED FOR SPEED
    # print("   -> Preparing user profile summaries...")
    df_user_profile = pl.DataFrame({"customer_id": [], "hist_brands": [], "hist_cats_l3": [], "hist_cats_l4": []}).cast({"customer_id": pl.Int64, "hist_brands": pl.List(pl.Utf8), "hist_cats_l3": pl.List(pl.Utf8), "hist_cats_l4": pl.List(pl.Utf8)})
    df_hist_brands_long = None
    # if item_lf is not None:
    #     cols_needed = ["item_id", "brand", "category_l3", "category"]
    #     available_cols = item_lf.collect_schema().names()
    #     selected_cols = [c for c in cols_needed if c in available_cols]
    #     item_small = item_lf.select(selected_cols)
    #     if "category" not in available_cols: item_small = item_small.with_columns(pl.lit("unknown").alias("category"))
    #     data_with_info = hist_clean.join(item_small, on="item_id", how="left")
    # else:
    #     data_with_info = hist_clean.with_columns([pl.lit("u").alias("brand"), pl.lit("u").alias("category_l3"), pl.lit("u").alias("category")])
    # df_user_profile = data_with_info.group_by("customer_id").agg([
    #     pl.col("brand").drop_nulls().unique().alias("hist_brands"),
    #     pl.col("category_l3").drop_nulls().unique().alias("hist_cats_l3"),
    #     pl.col("category").drop_nulls().unique().alias("hist_cats_l4")
    # ]).collect()
    # if item_lf is not None:
    #     df_hist_brands_long = data_with_info.select(["customer_id", "brand"]).unique().rename({"brand": "hist_brand_right"}).collect()
    # else:
    #     df_hist_brands_long = None

    # 7. Brand & Category Loyalty
    print("   -> Preparing Brand & Category Loyalty...")
    df_brand_loyalty = None
    df_cat_loyalty = None
    df_item = None
    if item_lf is not None:
        item_small = item_lf.select([
            pl.col("item_id").str.strip_chars(),
            pl.col("brand").fill_null("unknown").alias("brand"),
            pl.col("category_l2").fill_null("unknown").alias("category_l2")
        ]).collect()
        df_item = item_small
        
        df_brand_loyalty = (
            hist_clean.join(item_small.lazy(), on="item_id", how="inner")
            .group_by(["customer_id", "brand"])
            .agg(pl.len().cast(pl.Int16).alias("user_brand_count"))
            .collect()
        )
        df_cat_loyalty = (
            hist_clean.join(item_small.lazy(), on="item_id", how="inner")
            .group_by(["customer_id", "category_l2"])
            .agg(pl.len().cast(pl.Int16).alias("user_cat_count"))
            .collect()
        )
    # 8. Baby Age & Item Age Lookup
    print("   -> Preparing Baby Age & Item Age Lookups...")
    df_user_age = None
    df_item_age = None
    anchor_year, anchor_month = 2024, 12

    if item_lf is not None:
        item_age_expr = (
            pl.when(
                pl.col("age_group").str.contains("(?i)0m|sơ sinh|newborn") |
                pl.col("category_l2").str.contains("(?i)sơ sinh|bình sữa") |
                pl.col("category_l3").str.contains("(?i)sơ sinh|núm ty")
            ).then(2.0)
            .when(
                pl.col("age_group").str.contains("(?i)6m|7m|8m") |
                pl.col("category_l2").str.contains("(?i)ăn dặm|váng sữa|cháo") |
                pl.col("category_l3").str.contains("(?i)ăn dặm|váng sữa|cháo")
            ).then(7.0)
            .when(
                pl.col("age_group").str.contains("(?i)9m|10m|11m|12m") |
                pl.col("category_l2").str.contains("(?i)9m|số 2")
            ).then(10.0)
            .when(
                pl.col("age_group").str.contains("(?i)1y|12m-18m|18m") |
                pl.col("category_l2").str.contains("(?i)1-2y|số 3")
            ).then(15.0)
            .when(
                pl.col("age_group").str.contains("(?i)2y|24m|36m") |
                pl.col("category_l2").str.contains("(?i)2-3y|số 4")
            ).then(26.0)
            .when(
                pl.col("age_group").str.contains("(?i)3y|4y|5y") |
                pl.col("category_l2").str.contains("(?i)3-5y|từ 3y")
            ).then(36.0)
            .otherwise(-1.0)
            .cast(pl.Float32)
            .alias("item_age_months")
        )
        df_item_age = (
            item_lf
            .select([
                pl.col("item_id").cast(pl.String).str.strip_chars(),
                pl.col("age_group").fill_null("unknown"),
                pl.col("category_l2").fill_null("unknown"),
                pl.col("category_l3").fill_null("unknown")
            ])
            .with_columns(item_age_expr)
            .select(["item_id", "item_age_months"])
            .collect()
        )

    if user_lf is None and os.path.exists("data/table/user_data.parquet"):
        user_lf = pl.scan_parquet("data/table/user_data.parquet")

    if user_lf is not None:
        df_user_acc = (
            user_lf
            .select([
                pl.col("customer_id").cast(pl.Int64),
                (pl.min_horizontal([pl.lit(48.0), pl.col("account_age_days") / 30.4])).cast(pl.Float32).alias("account_age_months")
            ])
            .collect()
        )
        if df_item_age is not None:
            tx_with_age = (
                hist_clean
                .join(df_item_age.filter(pl.col("item_age_months") > 0).lazy(), on="item_id", how="inner")
                .select([
                    pl.col("customer_id").cast(pl.Int64),
                    pl.col("item_age_months"),
                    ((anchor_year - pl.col("created_date").dt.year()) * 12 + (anchor_month - pl.col("created_date").dt.month())).cast(pl.Float32).alias("elapsed_months")
                ])
                .with_columns(
                    (pl.col("item_age_months") + pl.col("elapsed_months")).alias("extrapolated_age")
                )
                .group_by("customer_id")
                .agg([
                    pl.col("extrapolated_age").max().alias("last_extrapolated_age")
                ])
                .collect()
            )
            df_user_age = (
                df_user_acc
                .join(tx_with_age, on="customer_id", how="left")
                .with_columns(
                    pl.when(pl.col("last_extrapolated_age").is_not_null())
                    .then(
                        pl.min_horizontal([
                            pl.lit(48.0),
                            0.6 * pl.col("last_extrapolated_age") + 0.4 * pl.col("account_age_months")
                        ])
                    )
                    .otherwise(pl.col("account_age_months"))
                    .fill_null(12.0)
                    .cast(pl.Float32)
                    .alias("inferred_baby_age")
                )
                .select(["customer_id", "inferred_baby_age"])
            )
        else:
            df_user_age = df_user_acc.rename({"account_age_months": "inferred_baby_age"})
    anchor_date = hist_clean.select(pl.col("created_date").max()).collect().item()
    
    # 8. Item Info Metadata - COMMENTED FOR SPEED
    df_item = None
    # if item_lf is not None:
    #     df_item = item_lf.select(selected_cols).collect()
    #     if "category" not in df_item.columns: df_item = df_item.with_columns(pl.lit("unknown").alias("category"))

    # [NEW] 9. Purchase Velocity - COMMENTED FOR SPEED
    # print("   -> Computing Purchase Velocity...")
    user_velocity_collected = None
    # if item_lf is not None:
    #     item_cats = item_lf.select(["item_id", "category_l3"]).unique().collect()
    #     user_velocity = (
    #         hist_clean
    #         .join(item_cats.lazy(), on="item_id", how="inner")
    #         .group_by(["customer_id", "category_l3"])
    #         .agg([
    #             pl.col("created_date").min().alias("first_purchase"),
    #             pl.col("created_date").max().alias("last_purchase"),
    #             pl.count().alias("total_purchases")
    #         ])
    #         .with_columns([
    #             ((pl.col("last_purchase") - pl.col("first_purchase")).dt.total_days() + 1).alias("active_days"),
    #             (pl.col("total_purchases") / ((pl.col("last_purchase") - pl.col("first_purchase")).dt.total_days() + 1))
    #                 .alias("purchase_velocity")
    #         ])
    #         .select(["customer_id", "category_l3", "purchase_velocity"])
    #     )
    #     user_velocity_collected = user_velocity.collect()
    
    # [NEW] 10. Word2Vec Item Embeddings - COMMENTED FOR SPEED
    # print("   -> Training Word2Vec item embeddings...")
    w2v_model = None
    user_purchase_seqs = None
    # try:
    #     user_seqs_df = (
    #         hist_clean
    #         .sort(["customer_id", "created_date"])
    #         .group_by("customer_id")
    #         .agg(pl.col("item_id").alias("items"))
    #         .collect()
    #     )
    #     sequences = [[str(item) for item in seq] for seq in user_seqs_df["items"].to_list()]
    #     w2v_model = Word2Vec(sentences=sequences, vector_size=64, window=10, min_count=2, 
    #                         workers=8, sg=1, epochs=5)
    #     print(f"      -> Trained embeddings for {len(w2v_model.wv)} items")
    #     user_purchase_seqs = user_seqs_df.to_pandas().set_index('customer_id')['items'].to_dict()
    # except Exception as e:
    #     print(f"      -> Warning: Word2Vec training failed: {e}")
    
    return df_cooc, df_brand_cooc, df_hist_long, df_hist_brands_long, df_user_profile, \
           df_item_stats, df_brand_loyalty, anchor_date, df_item, user_spending, item_prices, cat_time_stats, \
           user_velocity_collected, w2v_model, user_purchase_seqs , item_trends, df_price_stats, item_repurchase, df_cat_loyalty, df_user_age, df_item_age

# --- 2. VECTORIZED GENERATION ---
def generate_features(candidates_df, transaction_lf, item_lf, queries, cfg, model=None, feature_cols=None, user_lf=None, cache_dir=None):
    print(f"   [Input] Candidates Size: {candidates_df.height} rows")
    
    mode_name = "inference" if model is not None else "train"
    if cache_dir is not None:
        temp_dir = cache_dir
    else:
        temp_dir = f"artifacts/cache/temp_features_{mode_name}"
    success_flag = os.path.join(temp_dir, "_SUCCESS")

    os.makedirs(temp_dir, exist_ok=True)
    if os.path.exists(success_flag):
        print(f"   ✅ Found completion flag (_SUCCESS). Skipping generation step!")
        return pl.scan_parquet(f"{temp_dir}/part_*.parquet")
    if os.path.exists(temp_dir):
        print(f"   [Info] Directory {temp_dir} exists (but no success flag). Resuming...")
    
    if not hasattr(cfg, 'q_recent'): cfg.q_recent = queries['recent']
    
    # Unpack ALL tables (New: cat_time_stats, user_velocity, w2v_model, user_purchase_seqs)
    df_cooc, df_brand_cooc, df_hist_long, df_hist_brands_long, df_user_profile, \
    df_item_stats, df_brand_loyalty, anchor_date, df_item, user_spending, item_prices, cat_time_stats, \
    user_velocity, w2v_model, user_purchase_seqs , item_trends, df_price_stats, item_repurchase, df_cat_loyalty, df_user_age, df_item_age = prepare_lookup_tables(transaction_lf, item_lf, queries['history'], cfg, user_lf=user_lf)

    batch_size = 200000 
    total_rows = candidates_df.height
    pbar = tqdm(total=total_rows, desc=f"Vectorized {mode_name}")
    cand_lazy = candidates_df.lazy()

    pred_expr = None
    if model is not None and get_prediction_expr is not None:
        try:
            pred_expr = get_prediction_expr(model, feature_cols)
        except: pass

    for offset in range(0, total_rows, batch_size):
        file_name = f"{temp_dir}/part_{offset}.parquet"
        if os.path.exists(file_name):
            remaining = total_rows - offset
            step = batch_size if remaining > batch_size else remaining
            pbar.update(step)
            continue 

        chunk = cand_lazy.slice(offset, batch_size).collect()
        
        # 1. Metadata Join (brand, category_l2)
        if df_item is not None:
            chunk_final = chunk.join(df_item, on="item_id", how="left")
            chunk_final = chunk_final.with_columns([
                pl.col("brand").fill_null("unknown"),
                pl.col("category_l2").fill_null("unknown")
            ])
        else:
            chunk_final = chunk.with_columns([
                pl.lit("unknown").alias("brand"),
                pl.lit("unknown").alias("category_l2")
            ])

            # [NEW JOIN] 1. Trends - SKIPPED (COMMENTED)
        # chunk_final = chunk_final.join(item_trends, on="item_id", how="left")
        
        # [NEW JOIN] 2. Price Z-Score - SKIPPED (COMMENTED)
        # if df_price_stats is not None:
        #     chunk_final = chunk_final.join(df_price_stats, on="item_id", how="left")
        
        # [NEW JOIN] 3. Repurchase Rate - SKIPPED (COMMENTED)
        # chunk_final = chunk_final.join(item_repurchase, on="item_id", how="left")
            # 2. Co-occurrence - SKIPPED
        # chunk_cooc = chunk.join(df_hist_long, on="customer_id", how="left")
        # chunk_cooc = chunk_cooc.join(df_cooc, left_on=["item_id", "hist_item_id"], right_on=["item_id", "item_id_right"], how="left")
        # feat_cooc = chunk_cooc.group_by(["customer_id", "item_id"]).agg([
        #     (pl.col("cooc_score").max().fill_null(0) + 1).log10().alias("cooc_max"),
        #     pl.col("cooc_score").mean().fill_null(0).alias("cooc_mean"),
        #     pl.col("cooc_score").sum().fill_null(0).alias("cooc_sum"),
        #     pl.col("cooc_score").drop_nulls().len().alias("cooc_len")
        # ])
        # chunk_final = chunk_final.join(feat_cooc, on=["customer_id", "item_id"], how="left")
        chunk_final = chunk_final.with_columns([pl.lit(0.0).alias("cooc_max"), pl.lit(0.0).alias("cooc_mean"), pl.lit(0).alias("cooc_len")])

        # 3. Brand Cross-sell - SKIPPED
        # if df_brand_cooc is not None and df_hist_brands_long is not None:
        #     chunk_brand_cross = chunk_final.select(["customer_id", "item_id", "brand"]).join(df_hist_brands_long, on="customer_id", how="left")
        #     chunk_brand_cross = chunk_brand_cross.join(df_brand_cooc, left_on=["brand", "hist_brand_right"], right_on=["brand", "brand_right"], how="left")
        #     feat_brand_cross = chunk_brand_cross.group_by(["customer_id", "item_id"]).agg([
        #         pl.col("brand_cooc_score").sum().fill_null(0).alias("brand_cross_score"), 
        #         pl.col("brand_cooc_score").max().fill_null(0).alias("brand_cross_max")    
        #     ])
        #     chunk_final = chunk_final.join(feat_brand_cross, on=["customer_id", "item_id"], how="left")
        # else:
        chunk_final = chunk_final.with_columns([pl.lit(0).alias("brand_cross_score"), pl.lit(0).alias("brand_cross_max")])

        # 4. Stats, Profile, Popularity - MOSTLY SKIPPED
        # chunk_final = chunk_final.join(df_user_profile, on="customer_id", how="left")
        chunk_final = chunk_final.with_columns([pl.lit([]).alias("hist_brands"), pl.lit([]).alias("hist_cats_l3"), pl.lit([]).alias("hist_cats_l4")])
        
        if df_item_stats is not None:
            chunk_final = chunk_final.join(df_item_stats, on="item_id", how="left")
        else:
            chunk_final = chunk_final.with_columns(pl.lit(0).alias("global_item_count"))

        if df_brand_loyalty is not None:
            chunk_final = chunk_final.join(df_brand_loyalty, on=["customer_id", "brand"], how="left")
        chunk_final = chunk_final.with_columns([
            pl.col("user_brand_count").fill_null(0).cast(pl.Int16),
            (pl.col("user_brand_count").fill_null(0) > 0).cast(pl.Int8).alias("brand_match")
        ])

        if df_cat_loyalty is not None:
            chunk_final = chunk_final.join(df_cat_loyalty, on=["customer_id", "category_l2"], how="left")
        chunk_final = chunk_final.with_columns([
            pl.col("user_cat_count").fill_null(0).cast(pl.Int16),
            (pl.col("user_cat_count").fill_null(0) > 0).cast(pl.Int8).alias("cat_match")
        ])
        if df_user_age is not None:
            chunk_final = chunk_final.join(df_user_age, on="customer_id", how="left")
        chunk_final = chunk_final.with_columns(
            pl.col("inferred_baby_age").fill_null(12.0).cast(pl.Float32)
        )

        if df_item_age is not None:
            chunk_final = chunk_final.join(df_item_age, on="item_id", how="left")
        chunk_final = chunk_final.with_columns(
            pl.col("item_age_months").fill_null(-1.0).cast(pl.Float32)
        )

        chunk_final = chunk_final.with_columns([
            pl.when(pl.col("item_age_months") < 0)
            .then(0.0)
            .otherwise((pl.col("inferred_baby_age") - pl.col("item_age_months")).abs())
            .cast(pl.Float32)
            .alias("age_diff_months"),
            
            pl.when(
                (pl.col("item_age_months") < 0) |
                ((pl.col("inferred_baby_age") - pl.col("item_age_months")).abs() <= 4.0)
            )
            .then(1)
            .otherwise(0)
            .cast(pl.Int8)
            .alias("age_match")
        ])
        # if user_spending is not None and item_prices is not None:
        #     chunk_final = chunk_final.join(user_spending, on="customer_id", how="left")
        #     if "price" not in chunk_final.columns:
        #         chunk_final = chunk_final.join(item_prices, on="item_id", how="left")
        # else:
        chunk_final = chunk_final.with_columns([pl.lit(0).alias("user_avg_spend"), pl.lit(0).alias("price")])

        # [NEW] 5. Time Features (Category Cycles) - SKIPPED (COMMENTED)
        # if cat_time_stats is not None:
        #     chunk_final = chunk_final.join(cat_time_stats, on=["customer_id", "category_l3"], how="left")
        # else:
        chunk_final = chunk_final.with_columns([pl.lit(None).alias("last_cat3_date"), pl.lit(0).alias("user_cat3_buy_count")])
        
        # [NEW] 6. Purchase Velocity - SKIPPED (COMMENTED)
        # if user_velocity is not None:
        #     chunk_final = chunk_final.join(user_velocity, on=["customer_id", "category_l3"], how="left")
        #     chunk_final = chunk_final.with_columns([
        #         pl.col("purchase_velocity").fill_null(0).alias("purchase_velocity")
        #     ])
        # else:
        chunk_final = chunk_final.with_columns([pl.lit(0.0).alias("purchase_velocity")])

        # 6. Calc Features - SIMPLIFIED (ONLY item_pop_log)
        chunk_final = chunk_final.with_columns([
            pl.col("global_item_count").fill_null(0),
            (pl.col("global_item_count") + 1).log10().alias("item_pop_log"),
        ])
        
        # [NEW] 7. Query-level Features - SKIPPED (COMMENTED)
        # chunk_final = chunk_final.with_columns([
        #     pl.col("item_id").rank("dense").over("customer_id").alias("candidate_rank"),
        #     (pl.col("cooc_max") / pl.col("cooc_max").max().over("customer_id")).fill_null(0).alias("cooc_max_normalized"),
        #     pl.count().over("customer_id").alias("user_candidate_count")
        # ])
        
      # [NEW] 8. Word2Vec Item Similarity - SKIPPED (COMMENTED)
        if False:  # w2v_model is not None and user_purchase_seqs is not None:
            print("   -> Calculating Word2Vec Sims (Vectorized)...")
            
            # 1. Pre-normalize Vectors (QUAN TRỌNG)
            # Chuẩn hóa vector về độ dài 1. Khi đó: Cosine Sim = Dot Product
            # Giúp bỏ qua bước chia cho norm (căn bậc 2) trong vòng lặp -> Cực nhanh
            w2v_model.wv.fill_norms(force=True)
            
            # Lấy toàn bộ vector item ra RAM để tra cứu nhanh hơn truy cập vào model class
            # key_to_index giúp map item_id string sang index của matrix
            try:
                # Gensim 4.x
                key_to_index = w2v_model.wv.key_to_index 
                vectors = w2v_model.wv.get_normed_vectors()
            except AttributeError:
                # Gensim 3.x fallback
                key_to_index = {k: i for i, k in enumerate(w2v_model.wv.index2word)}
                vectors = w2v_model.wv.vectors_norm

            # 2. Convert Data sang List để xử lý (Nhanh hơn Pandas iterrows)
            # Lấy 2 cột cần thiết
            data_pairs = chunk_final.select(["customer_id", "item_id"]).to_numpy()
            
            w2v_sims = []
            
            # 3. Loop với Numpy Operations (Thay vì Scikit-Learn)
            for cust_id, item_id in data_pairs:
                cand_item = str(item_id).strip()
                
                # Check Candidate có trong vocab không
                if cand_item not in key_to_index:
                    w2v_sims.append([0.0, 0.0, 0.0])
                    continue
                
                # Lấy vector candidate (O(1) lookup)
                cand_idx = key_to_index[cand_item]
                cand_vec = vectors[cand_idx] # Shape: (128,)
                
                # Lấy lịch sử user
                hist_items = user_purchase_seqs.get(cust_id, [])
                if len(hist_items) == 0: 
                    w2v_sims.append([0.0, 0.0, 0.0])
                    continue
                
                # Lấy indices của các item trong lịch sử (Filter item có trong vocab)
                hist_indices = [key_to_index[str(h).strip()] for h in hist_items if str(h).strip() in key_to_index]
                
                if not hist_indices:
                    w2v_sims.append([0.0, 0.0, 0.0])
                    continue
                
                # [THẦN CHÚ TỐC ĐỘ] Matrix Multiplication thay vì Loop
                # hist_vecs shape: (N_history, 128)
                # cand_vec shape:  (128,)
                # Dot product ->   (N_history,) chứa toàn bộ cosine similarity
                hist_vecs = vectors[hist_indices]
                sims = np.dot(hist_vecs, cand_vec)
                
                # Tính Mean/Max/Min bằng Numpy (C code)
                w2v_sims.append([
                    float(np.mean(sims)),
                    float(np.max(sims)),
                    float(np.min(sims))
                ])
            
            # 4. Gán ngược lại Polars
            sim_matrix = np.array(w2v_sims, dtype=np.float32)
            
            w2v_df = pl.DataFrame({
                "w2v_sim_mean": sim_matrix[:, 0],
                "w2v_sim_max":  sim_matrix[:, 1],
                "w2v_sim_min":  sim_matrix[:, 2]
            })
            
            chunk_final = pl.concat([chunk_final, w2v_df], how="horizontal")

        else:
            # Fallback - SKIPPED (No Word2Vec)
            pass
            # chunk_final = chunk_final.with_columns([
            #     pl.lit(0.0).alias("w2v_sim_mean"),
            #     pl.lit(0.0).alias("w2v_sim_max"),
            #     pl.lit(0.0).alias("w2v_sim_min")
            # ])
        
        # All other features commented - only item_pop_log remains
        # chunk_final = chunk_final.with_columns([
        #     pl.col("price_diff_abs").fill_null(99999),
        #     pl.col("price_ratio").fill_null(1.0)
        # ])

        # chunk_final = chunk_final.with_columns([
        #     pl.lit(0).alias("trend_7d"),
        #     pl.lit(0).alias("trend_30d"),
        #     pl.lit(0.0).alias("price_zscore"),
        #     pl.lit(0.0).alias("item_repurchase_rate"),
        #     pl.lit(0.0).alias("trend_momentum"),
        # ])
        
        if "candidate_score" not in chunk_final.columns:
            chunk_final = chunk_final.with_columns(pl.lit(0.0, dtype=pl.Float32).alias("candidate_score"))
        if "candidate_rank" not in chunk_final.columns:
            chunk_final = chunk_final.with_columns(pl.lit(999, dtype=pl.Int16).alias("candidate_rank"))

        feature_cols_default = [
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
        if feature_cols is not None:
            final_cols = [c for c in feature_cols if c in chunk_final.columns]
        else:
            final_cols = [c for c in feature_cols_default if c in chunk_final.columns]
        if model is not None:
            if pred_expr is not None:
                result_df = (
                    chunk_final
                    .select(["customer_id", "item_id"] + final_cols)
                    .with_columns([pl.col(c).cast(pl.Float32) for c in final_cols])
                    .with_columns(pred_expr.cast(pl.Float32))
                )
                cols_to_save = ["customer_id", "item_id", "pred_score"] + final_cols
                result_df.select(cols_to_save).write_parquet(file_name)
            else:
                X_test = chunk_final.select(final_cols).to_numpy()
                np.nan_to_num(X_test, copy=False, nan=0.0)
                if hasattr(model, "predict_proba"):
                    scores = model.predict_proba(X_test)[:, 1]
                else:
                    scores = model.predict(X_test)
                
                cols_to_save = ["customer_id", "item_id"] + final_cols
                result_df = chunk_final.select(cols_to_save).with_columns(pl.Series("pred_score", scores).cast(pl.Float32))
                result_df.write_parquet(file_name)
        else:
            cols_to_save = ["customer_id", "item_id", "target"] + final_cols
            if "created_date" in chunk_final.columns: cols_to_save.append("created_date")
            chunk_final.select(cols_to_save).write_parquet(file_name)

        pbar.update(batch_size if offset + batch_size <= total_rows else total_rows - offset)
        del chunk_final, chunk
        # del chunk_cooc, feat_cooc  # These are commented out now
    
    pbar.close()
    if not os.path.exists(success_flag):
        with open(success_flag, 'w') as f: f.write("done")
    
    # Cleanup (only the ones that exist)
    if 'df_item_stats' in locals(): del df_item_stats
    # del df_cooc, df_hist_long, df_user_profile, df_item, df_brand_loyalty  # These are now empty DataFrames
    # if 'cat_time_stats' in locals(): del cat_time_stats
    # if 'user_velocity' in locals(): del user_velocity
    gc.collect()

    return pl.scan_parquet(f"{temp_dir}/part_*.parquet")