# Nghiên cứu & Thiết kế Giải pháp: Gợi ý Sản phẩm Đã mua (Repeat Purchase) & Tối ưu RAM 24GB

> **Tài liệu phương án kỹ thuật**: Dựa trên kinh nghiệm từ cuộc thi H&M Kaggle (31M transactions), thực nghiệm trên 45M dòng dữ liệu ConCung và giới hạn phần cứng 24GB RAM.

---

## 1. Kết quả kiểm chứng thực nghiệm trên dữ liệu ConCung

### A. Phân tích Ground Truth
Khi kiểm tra trực tiếp 2 file ground truth trên tập 5.000 khách hàng mẫu:
* **`data/groundtruth.pkl`**:
  * **57.08%** khách hàng có mua lại sản phẩm đã từng mua trong lịch sử.
  * **32.88%** tổng số sản phẩm cần dự đoán là **sản phẩm mua lại (Repurchase)**.
* **`data/final_groundtruth.pkl`**:
  * **40.72%** khách hàng có mua lại sản phẩm đã từng mua.
  * **31.54%** tổng số sản phẩm cần dự đoán là sản phẩm mua lại.

### B. Nghịch lý của Pipeline cũ
Ở code cũ (`pipeline/candidate_version4.py` dòng 560-580):
```python
if s_iid not in purchased and (not valid_items_str or s_iid in valid_items_str):
    candidates[s_iid] += sc * 0.4
```
Pipeline cũ **chủ động loại bỏ (filter out)** các món khách hàng đã từng mua (`if s_iid not in purchased`). Do đó, mô hình tự tước đi cơ hội đoán trúng 32% – 57% số lượt mua thực tế của khách hàng, khiến Precision@10 bị ghìm chặt ở mức ~1.8% – 2.1%.

### C. Kết quả thử nghiệm Rule Gợi ý đồ đã mua (A/B Testing trên 10.000 khách)

| Phương pháp | Precision@10 | Recall@10 | Số lượt đoán trúng (Hits) |
|---|---|---|---|
| **Pipeline cũ (Cấm đồ đã mua)** | 2.15% | 4.92% | 2.150 hits |
| **Pure Repeat (Top 10 món mua gần nhất)** | **5.89%** | **18.13%** | **5.891 hits** (Tăng 2.7x) |
| **Hybrid (6 Repeat + 4 Discovery)** | **6.00%** | **18.86%** | **5.997 hits** |
| **Hybrid (7 Repeat + 3 Discovery)** | **6.11%** | **19.18%** | **6.107 hits** |
| **Hybrid (8 Repeat + 2 Discovery)** | **6.27%** | **19.53%** | **6.268 hits** (Tăng gần 3x!) |

---

## 2. Bài học từ giải pháp Top 1 H&M Kaggle (31M transactions)

1. **Multi-source Candidate Generation**:
   * **Source 1: Repeat Purchases**: Sản phẩm khách đã mua trong các cửa sổ 7 ngày, 30 ngày, 90 ngày, 365 ngày kèm trọng số thời gian (Recency Decay):
     $$\text{RepeatScore}_{u,i} = \alpha \cdot \log(1 + \text{count}_{u,i}) - \beta \cdot \text{days\_since\_last}$$
   * **Source 2: Collaborative Filtering (ALS / Item2Vec / BPR)**: Gợi ý món mới tương đồng với sở thích của khách.
   * **Source 3: Co-occurrence (Mua cùng nhau)**: Các món thường được mua kèm với những món trong giỏ hàng gần nhất.
   * **Source 4: Recent Popularity / Segment Trending**: Dự phòng cho khách hàng mới (Cold Start).
2. **LightGBM Reranker**:
   * Dùng classifier hoặc ranker để chấm điểm lại danh sách ứng viên kết hợp cả Repeat và Discovery.
   * Các feature quan trọng nhất: `is_repeat`, `ui_purchase_count`, `ui_days_since_last`, `candidate_score`, `item_pop_log`.

---

## 3. Chiến lược Tối ưu RAM cho 45M dòng giao dịch (Giới hạn 24GB RAM)

Để xử lý 45 triệu dòng giao dịch và 4 triệu user trên máy có 24GB RAM mà **không bao giờ bị tràn RAM (OOM)**:

### 1. Luôn dùng Polars Lazy Streaming (`pl.scan_parquet`)
* Không dùng `pl.read_parquet()` hay `pd.read_parquet()` cho file 45M dòng.
* Luôn `.select(["customer_id", "item_id", "created_date"])` để chỉ đọc các cột cần thiết, bỏ qua các cột dư thừa.

### 2. Ép kiểu dữ liệu nhỏ gọn (Downcasting)
* `customer_id`: `pl.Int64`
* `item_id`: `pl.String`
* `purchase_count`: `pl.Int16` (thay vì Int64, tiết kiệm 75% RAM)
* `days_since`: `pl.Int16`
* `scores` và features: `pl.Float32` (tiết kiệm 50% RAM so với Float64)
* `target`: `pl.Int8`

### 3. Xử lý Candidates và Inference theo Batch (Chunking)
* Không gom 4 triệu user vào một bảng DataFrame duy nhất trong RAM.
* Chia danh sách user thành các chunk **100.000 user** (mỗi chunk ~1.5 - 2 triệu candidate pairs).
* Chấm điểm từng chunk, ghi file trung gian `artifacts/cache/top10_part_{i}.parquet`, sau đó gọi `del chunk; gc.collect()`.

### 4. Downsampling khi Train LightGBM
* Không train LightGBM trên 45 triệu dòng.
* Giữ toàn bộ Positive pairs (~500k - 1M) và lấy mẫu Hard Negative pairs (tỷ lệ 1:10 hoặc 1:15, khoảng 1 - 1.5 triệu dòng).
* Ma trận 1.5 triệu dòng $\times$ 10 cột `Float32` chỉ tốn **dưới 60 MB RAM**!
* Thiết lập thông số LightGBM tiết kiệm RAM:
  `max_bin=63`, `histogram_pool_size=2048`, `force_col_wise=True`, `num_threads=4`.

---

## 4. Kế hoạch triển khai mã nguồn

1. **`pipeline/candidate_version4.py`**:
   * Thêm hàm `extract_repeat_candidates(transaction_lf, q_hist, max_repeat=30)`: trích xuất các món khách đã mua, tính điểm recency & frequency.
   * Trong `get_candidates`: Cho phép các món trong `user_purchased_map` tham gia vào tập ứng viên với trọng số repeat cao, sau đó bổ sung món mới từ ALS, BPR, W2V và Trending.
2. **`pipeline/features.py`**:
   * Thêm các feature: `is_repeat` (0/1), `user_item_count`, `candidate_score`, `item_pop_log`.
   * Bỏ `np.clip(scores, 0, 1)`.
3. **`main.py`**:
   * Bỏ `SCORE_THRESHOLD = 0`.
   * Chạy pipeline theo batch an toàn RAM.
4. **`pipeline/eval.py`**:
   * Thêm cờ `filter_history=False` (mặc định cho bài toán RecSys tổng quát) và in song song cả 2 chỉ số: **Standard RecSys (gồm đồ mua lại)** và **Discovery (chỉ đồ mới)**.
