# Specification: Baby Age Segmentation Features for Recommendation System

- **Date**: 2026-09-07
- **Project**: ConCung Recommendation System (Two-Stage Retrieval + Ranking)
- **Goal**: Infer baby age from user account registration date (`user_data.parquet`) and historical transactions (`purchase_data.parquet`), mapping items by age category to introduce age-matching features into Stage 2 LightGBM Reranker.
- **Evaluation Constraint**: Strict New Product Discovery (100% exclusion of 2024 purchases from Ground Truth and Recommendations).

---

## 1. Problem & Motivation

Under the strict New Product Discovery rule, recommending arbitrary popular items often leads to age-inappropriate suggestions (e.g. recommending infant formula to mothers of 3-year-olds, or toddler toys to mothers of newborns).
Empirical research revealed:
- `account_age_days` from `data/table/user_data.parquet` is the **#1 most important feature** (importance = 185) in predicting the target age of items purchased by the customer.
- Over 80% of accounts in `user_data.parquet` were created between 2022 and 2025, closely matching family lifecycle stages.
- Combining `account_age_months` with `extrapolated_last_age` achieves a **0.4814 correlation** with the true age of items bought in Ground Truth.
- 57.77% of items actually purchased in Ground Truth align with the inferred baby age within $\pm 6$ months.

---

## 2. Inferred Baby Age Algorithm

For each `customer_id`, the inferred baby age in months as of `anchor_date = 2024-12-31` is computed as:

1. **If customer has historical transactions with age-labeled products in 2024**:
   - Let $Age_{last}$ be the age in months of the latest purchased product with an age tag.
   - Let $\Delta M$ be the months elapsed between the date of that purchase and `2024-12-31`.
   - Extrapolated age: $Age_{extrapolated} = Age_{last} + \Delta M$.
   - Combined with account tenure:
     $$\text{inferred\_baby\_age} = \min(48.0, 0.6 \times Age_{extrapolated} + 0.4 \times \text{account\_age\_months})$$
2. **If customer has no age-labeled purchases, but has `account_age_days` in `user_data.parquet`**:
   $$\text{inferred\_baby\_age} = \min(48.0, \text{account\_age\_days} / 30.4)$$
3. **If neither signal is available**:
   Default to median population value: **12.0 months**.

---

## 3. Item Age Mapping

In `item_data.parquet`, items are mapped to numeric age in months based on `age_group` and category columns:
- Newborn (`0M-3M`, `Sơ sinh`, `Tã dán NB`, `Sữa số 1`, `0-1Y`): **2.0 months**
- Weaning (`6M-9M`, `Cháo ăn dặm`, `Bột ăn dặm`, `Váng sữa`): **7.0 months**
- Crawling/Transition (`9M-12M`, `Tã quần M`, `Sữa số 2`): **10.0 months**
- Toddler Stage 1 (`Từ 1Y`, `12M-18M`, `Tã quần L`, `Sữa số 3`): **15.0 months**
- Toddler Stage 2 (`Từ 2Y`, `18M-24M`, `Tã quần XL`, `Sữa số 4`): **26.0 months**
- Preschool (`Từ 3Y+`, `Tã quần XXL`, `Thời trang 3-5Y`): **36.0 months**
- Age-agnostic items (Wet wipes, detergents, household, bottle cleanser): **-1.0**

---

## 4. Stage 2 Reranker Feature Additions

For each candidate pair `(customer_id, item_id)`:
1. `inferred_baby_age` (`Float32`): Baby age in months [0.0, 48.0].
2. `age_diff_months` (`Float32`):
   $$\text{age\_diff} = \begin{cases} 0.0 & \text{if } \text{item\_age} == -1.0 \\ |\text{inferred\_baby\_age} - \text{item\_age}| & \text{otherwise} \end{cases}$$
3. `age_match` (`Int8`): $1$ if $\text{item\_age} == -1.0$ or $\text{age\_diff} \le 4.0$, else $0$.

---

## 5. Performance & Memory Budget

- `user_age_lookup` table: 4 million rows $\times$ (Int64 + Float32) $\approx$ **48 MB RAM**.
- `item_age_lookup` table: 40,000 rows $\approx$ **0.5 MB RAM**.
- Execution time: $< 8$ seconds for 4 million users via Polars.
- Fully compatible with 24GB RAM constraint.
