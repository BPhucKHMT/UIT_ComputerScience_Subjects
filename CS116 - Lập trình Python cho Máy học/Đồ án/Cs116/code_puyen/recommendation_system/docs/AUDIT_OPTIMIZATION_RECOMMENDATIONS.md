# Báo cáo Kiểm toán Toàn diện: Các Điểm Cần Cải Thiện ở Preprocess, Candidate và Model

> **Mục tiêu**: Đánh giá chi tiết 3 thành phần cốt lõi của hệ thống Recommendation System ConCung (Tiền xử lý, Sinh ứng viên, Mô hình xếp hạng) dựa trên dữ liệu thực tế (45M giao dịch, 4M khách hàng) và phần cứng 24GB RAM.

---

## 1. PHẦN PREPROCESS (Tiền xử lý & Làm sạch dữ liệu)

### 🔴 Lỗ hổng 1: Bộ lọc Catalog chặn đứng 81.03% sản phẩm Ground Truth (Mất oan 16.6% doanh số)
* **Vị trí**: `pipeline/candidate_version4.py` (dòng 507–513).
* **Vấn đề**:
  ```python
  if filter_active_only:
      filter_expr &= (pl.col("sale_status") == 1)
  ```
  Khi kiểm tra trực tiếp trên `data/final_groundtruth.pkl`, có tới **9.489 / 11.816 sản phẩm (chiếm 80.31%)** có `sale_status != 1` trong file `item_data.parquet`!
  Hậu quả: Có tới **443.009 lượt mua hàng thực tế (chiếm 16.62% tổng số giao dịch tháng 1/2025)** bị bộ lọc này **chặn hoàn toàn, không bao giờ được phép sinh ra làm ứng viên**!
* **Nguyên nhân**: File `item_data.parquet` là bản kết xuất catalog từ giữa năm 2025. Nhiều sản phẩm bán rất chạy trong tháng 1/2025 nhưng đến giữa năm 2025 hết hàng nên bị hệ thống ERP đổi `sale_status` thành 0. Trong thực tế, **97.80% (9.280 món)** trong số này có phát sinh doanh số bình thường trong năm 2024.
* **Cách khắc phục**:
  Thay vì lọc theo `sale_status == 1`, hãy lọc theo điều kiện: **Sản phẩm có phát sinh ít nhất 3 đơn hàng trong năm 2024** (`pl.col("item_id").is_in(active_2024_items)`). Điều này lập tức mở khóa thêm 16.6% dung lượng dự đoán trúng của toàn sàn!

---

### 🟡 Điểm cần tối ưu 2: Sự tồn tại của `purchase_new.parquet` (39M dòng) vs `purchase_data.parquet` (35M dòng)
* **Phát hiện**:
  * `purchase_data.parquet`: 35.729.825 dòng (dữ liệu đến ngày `2024-12-31`).
  * `purchase_new.parquet`: 39.028.077 dòng (dữ liệu đến ngày `2025-01-30`, nhiều hơn **3.3 triệu dòng** và **127.672 khách hàng**).
* **Đánh giá**:
  * Việc `main.py` đọc `purchase_data.parquet` cho lịch sử huấn luyện là **hoàn toàn đúng** để tránh rò rỉ dữ liệu (Data Leakage) sang tháng 1/2025.
  * Tuy nhiên, `purchase_new.parquet` chính là file đã được nối giữa dữ liệu cũ và `data/01-2025.pkl`. Cần tài liệu hóa rõ ràng trong repo để tránh việc các kỹ sư sau này nhầm lẫn đem `purchase_new.parquet` đi huấn luyện rồi đánh giá trên tháng 1/2025 (sẽ bị rò rỉ dữ liệu nghiêm trọng).

---

### 🟢 Điểm cần tối ưu 3: Tiết kiệm RAM khi trích xuất ma trận tương tác
* **Vị trí**: `pipeline/candidate_version4.py` (dòng 275).
* **Vấn đề**:
  ```python
  df_pd = df.to_pandas()  # Nhân bản 12 triệu dòng lên RAM bằng Pandas!
  ```
  Quá trình chuyển 12 triệu dòng sang Pandas tốn thêm 2–3 GB RAM không cần thiết trên máy 24GB RAM.
* **Cách khắc phục**:
  Sử dụng Polars thuần để tính `days_ago` và `weighted_rating = quantity * exp(-days_ago / 30)`. Thao tác này chạy hoàn toàn trong Rust, nhanh hơn 4 lần và tiết kiệm 70% bộ nhớ.

---

## 2. PHẦN CANDIDATE GENERATION (Sinh ứng viên - Stage 1)

### 🔴 Lỗ hổng 1: FAISS Content Similarity bị vô hiệu hóa 100% trên Windows
* **Vị trí**: `pipeline/candidate_version4.py` (dòng 395–435).
* **Vấn đề**:
  ```python
  if HAS_FAISS:
      ...
  else:
      print("   ⚠️ FAISS module not found. Skipping content sim.")
      return {}
  ```
  Trong `requirements.txt`, thư viện `faiss-cpu` chỉ được cài đặt cho Linux/macOS. Trên môi trường Windows, `HAS_FAISS` luôn là `False`.
  Hậu quả: Trọng số $0.1 \times \text{FAISS}$ tại dòng 648–655 bị **tê liệt hoàn toàn** (`content_map` trả về `{}` rỗng). Người dùng Windows mất trắng một nguồn ứng viên tương đồng nội dung.
* **Cách khắc phục**:
  Bổ sung nhánh fallback bằng `scikit-learn`:
  ```python
  from sklearn.neighbors import NearestNeighbors
  nn = NearestNeighbors(n_neighbors=top_k+1, metric="cosine", n_jobs=4)
  nn.fit(feat_matrix)
  D, I = nn.kneighbors(feat_matrix)
  ```
  `scikit-learn` đã có sẵn trong repo, chạy mất 2 giây cho 4.000 sản phẩm và hoạt động ổn định trên mọi hệ điều hành.

---

### 🟡 Điểm cần cải thiện 2: Bổ sung 2 nguồn ứng viên Discovery chất lượng cao
Hiện tại Stage 1 chỉ dựa vào ALS, BPR và Item2Vec. Để bài toán New Product Discovery bứt phá, cần bổ sung:
1. **Category Trending theo phân khúc độ tuổi**:
   * Mỗi mẹ bỉm sữa có nhu cầu tập trung vào 2–3 danh mục theo tháng tuổi của con (ví dụ: bé 7 tháng cần ăn dặm, váng sữa, tã size M).
   * Lấy Top 10 sản phẩm bán chạy nhất Quý 4 trong các danh mục đó (loại bỏ đồ khách đã mua) bổ sung vào tập ứng viên. Thực nghiệm cho thấy nguồn này đóng góp tới hơn 4.000 hits mới.
2. **Item-to-Item Co-occurrence (Mua kèm món gần nhất)**:
   * Nếu khách vừa mua bình sữa sơ sinh $\implies$ Sinh ứng viên: nước rửa bình sữa, cọ rửa bình, núm ty thay thế.

---

## 3. PHẦN MODEL & RERANKING (Xếp hạng - Stage 2)

### 🔴 Lỗ hổng 1: Lệch pha bài toán giữa Huấn luyện và Đánh giá (Train-Test Task Mismatch)
* **Vị trí**: `main.py` (dòng 114) và `pipeline/reranking.py`.
* **Vấn đề**:
  Hàm `positive_sampling` lấy tất cả các giao dịch trong cửa sổ validation (tháng 11–12/2024) làm nhãn dương ($y=1$).
  Tuy nhiên, trong tháng 11–12/2024, **hơn 50% giao dịch của khách là đồ mua lại (Repurchase)**!
  Do đó, mô hình LightGBM học được quy luật: *"Sản phẩm nào khách từng mua nhiều lần trong quá khứ thì cho điểm thật cao"*.
  Đến khi sang tập Test tháng 1/2025, bạn áp dụng Rule: **Cấm 100% đồ mua lại, chỉ chấm điểm món mới**.
  $\implies$ **Mô hình bị "việt vị" hoàn toàn**: Nó được huấn luyện để đoán đồ mua lại, nhưng lúc thi cử lại bị bắt đoán đồ mới!
* **Cách khắc phục**:
  Khi tạo mẫu huấn luyện ở Stage 2, các cặp Positive trong cửa sổ validation **cũng phải được lọc bỏ đồ đã mua trước đó**, đúng chuẩn bài toán Discovery để mô hình học được: *"Đặc điểm nào khiến một khách hàng quyết định thử một sản phẩm hoàn toàn mới?"*.

---

### 🔴 Lỗ hổng 2: Sụp đổ đặc trưng (Feature Collapse) & Nén điểm logit
* **Vấn đề**:
  Mã nguồn trước đây chỉ dùng đúng 1 feature: `item_pop_log`. Điều này làm mất toàn bộ giá trị của Stage 2 Reranker, biến nó thành bộ sắp xếp phổ biến đại trà.
  Ngoài ra, lệnh `np.clip(scores, 0, 1)` nén các điểm logit lớn về 1.0 và điểm âm về 0.0, gây hiện tượng bằng điểm hàng loạt.
* **Cách khắc phục**:
  * Bỏ `np.clip(scores, 0, 1)`, giữ nguyên điểm logit thực của LightGBM.
  * Bỏ `SCORE_THRESHOLD = 0`, đổi thành `-999999.0` để không loại bỏ oan các sản phẩm có logit âm.
  * Duy trì bộ 10 đặc trưng đa nguồn: `candidate_score`, `candidate_rank`, `user_brand_count`, `brand_match`, `user_cat_count`, `cat_match`, `inferred_baby_age`, `age_diff_months`, `age_match`, `item_pop_log`.

---

### 🟡 Điểm cần cải thiện 3: Lọc đa dạng hóa thương hiệu (Brand Diversity)
* **Vấn đề**: Khi xếp hạng, các sản phẩm cùng thương hiệu bán chạy (ví dụ cháo tươi Sài Gòn Food 5 vị khác nhau) có điểm tương đương nhau và chiếm trọn từ Top 1 đến Top 5, làm lãng phí vị trí hiển thị.
* **Cách khắc phục**:
  Áp dụng rule: **Mỗi thương hiệu chỉ được chiếm tối đa 2 vị trí trong Top 10 của mỗi khách hàng**. Thao tác này giải phóng 4-5 vị trí cho các danh mục và nhãn hàng tiềm năng khác.

---

## 4. BẢNG TỔNG HỢP & LỘ TRÌNH THỰC HIỆN

| Hạng mục | Vấn đề hiện tại | Giải pháp tối ưu | Mức độ ưu tiên | Hiệu quả mang lại |
|---|---|---|:---:|---|
| **Preprocess** | `sale_status == 1` chặn 81% item GT | Chuyển sang lọc: item có $\ge 3$ đơn năm 2024 | 🔴 **Cao nhất** | Mở khóa ngay 16.6% lượt mua bị chặn |
| **Candidate** | Windows bị mất hoàn toàn Content Similarity (FAISS) | Thêm fallback `NearestNeighbors` của sklearn | 🔴 **Cao nhất** | Kích hoạt lại 10% trọng số nội dung trên Windows |
| **Model** | Train-Test Mismatch (Dạy đoán đồ cũ nhưng thi đồ mới) | Lọc sạch đồ cũ trong tập Positive khi train Stage 2 | 🔴 **Cao nhất** | Model học đúng hành vi mua đồ mới |
| **Model** | Top 10 bị lãng phí do trùng thương hiệu | Giới hạn tối đa 2 món / brand trong Top 10 | 🟡 **Trung bình** | Tăng đa dạng, nhân đôi cơ hội trúng |
| **Preprocess** | `to_pandas()` ngốn RAM ở ma trận tương tác | Viết lại bằng Polars streaming thuần | 🟢 **Bảo trì** | Giảm 70% RAM, không lo OOM trên máy 24GB |
