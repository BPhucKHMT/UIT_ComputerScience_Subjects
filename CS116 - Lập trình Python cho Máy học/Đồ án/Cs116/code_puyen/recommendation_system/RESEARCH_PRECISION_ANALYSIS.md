# Nghiên cứu chuyên sâu: Vì sao Precision@10 của Two-Stage Pipeline < 2% và Giải pháp

> **Tài liệu nghiên cứu**: Phân tích nguyên nhân gốc rễ (Root Cause Analysis) và giải pháp nâng cao độ chính xác của hệ thống Recommendation System 2-Stage ConCung.

---

## 1. Tóm tắt cốt lõi: Nghịch lý toán học của Precision@10

Con số **Precision@10 chưa đến 2% (khoảng 1.8% – 2.15%)** thoạt nhìn có vẻ rất thấp (tưởng chừng 2% trên 100%), nhưng khi phân tích dữ liệu thực tế, **đây là hệ quả của 2 nhóm nguyên nhân**:

1. **Giới hạn toán học của tập Ground Truth (The Denominator Effect)**:
   - Trong bài toán *New Product Discovery* (loại bỏ đồ mua lại), **35.71% khách hàng chỉ mua đúng 1 món mới** và **54.69% khách hàng mua $\le 2$ món mới**.
   - Nếu khách chỉ mua 1 món, số hit tối đa trong Top 10 chỉ có thể là 1 $\implies$ **Precision@10 tối đa của khách đó chỉ là $1/10 = 10\%$**.
   - **Trần lý thuyết tối đa (Theoretical Maximum Ceiling)** của Precision@10 trên toàn bộ tập dữ liệu này (kể cả khi mô hình hoàn hảo 100% Recall) **chỉ đạt tối đa 32.73%**.
   - Mối quan hệ giữa Precision và HitRate:
     $$\text{Precision@10} = \frac{\text{Hits}}{10} = \frac{\text{HitRate@10}}{10} \quad (\text{khi } |GT|=1)$$
   - Con số **2.1% Precision@10** thực chất tương đương với **Recall@10 / HitRate@10 đạt ~21.1%** (tức là cứ 5 khách hàng thì mô hình đoán trúng món đồ mới trong Top 10 cho 1 khách giữa hơn 40.000 sản phẩm).

2. **Các lỗi suy giảm hiệu năng kỹ thuật trong mã nguồn (Bottlenecks)**:
   - **Feature Collapse**: Stage 2 (Reranker) chỉ dùng đúng 1 feature duy nhất là `item_pop_log`, vô tình biến mô hình LightGBM thành bộ sắp xếp độ phổ biến toàn sàn (unpersonalized popularity sorter), làm mất hoàn toàn tính cá nhân hóa của ALS/BPR ở Stage 1.
   - **Score Clipping**: Hàm inference dùng `np.clip(scores, 0.0, 1.0)` với `LGBMRanker` vốn cho ra điểm logit không giới hạn, dẫn đến hiện tượng nén điểm và bằng điểm hàng loạt.
   - **Lệch cửa sổ lọc lịch sử**: `candidate_version4.py` chỉ lọc lịch sử mua trong 120 ngày (`q_hist`), nhưng `eval.py` lọc lịch sử trên toàn bộ bảng giao dịch hơn 1 năm. Kết quả là mô hình gợi ý các món khách mua cách đây 6 tháng, bị `eval.py` gạt đi tính là 0 điểm.
   - **Debug Truncation**: Trong `main.py` có đoạn code debug giới hạn `head(1000)` khách hàng khiến hơn 99% khách bị đẩy vào nhánh fallback đại trà.

---

## 2. Dữ liệu thực nghiệm & Giới hạn trần (Theoretical Ceiling)

Phân tích trực tiếp trên file `data/final_groundtruth.pkl` (644.970 khách hàng) và `data/table/purchase_data.parquet`:

| Chỉ số phân tích | Giá trị thực tế trên tập Test | Ý nghĩa kỹ thuật |
|---|---|---|
| Tổng số user trong Ground Truth | **644.970** | Tập đánh giá lớn |
| Số lượng item mua trung bình / user | **4.13 món** (Raw) $\to$ **3.60 món** (New items) | Khách mua ít món mới trong cửa sổ test |
| Tỷ lệ user chỉ mua đúng **1 món mới** | **35.71%** | Max Precision@10 cho nhóm này là **10.0%** |
| Tỷ lệ user mua **$\le 2$ món mới** | **54.69%** | Max Precision@10 cho nhóm này là **20.0%** |
| User chỉ mua lại đồ cũ (100% repurchase) | **10.56%** (2.113 / 20.000 user mẫu) | Bị `eval.py` loại bỏ không tính vào metric |
| **Trần Precision@10 lý thuyết tối đa** | **32.73%** | **Không bao giờ có thể đạt 100%** |
| Recall@10 hiện tại từ Stage 1 Candidates | **21.11%** (theo `recall_metrics.json`) | Đạt ~21.1% trong Top 10 |
| **Precision@10 thực tế đo được** | **2.11% – 2.15%** | **$21.11\% \div 10 \approx 2.11\%$** |

> 📌 **Kết luận 1**: Bản thân metric Precision@K khi $K=10$ trên tập ground truth thưa (sparse, ít item) luôn có giá trị danh nghĩa nhỏ. Đo lường chất lượng nên nhìn song song vào **Recall@10 (~21%)** và **NDCG@10**.

---

## 3. 6 Nguyên nhân kỹ thuật làm Precision bị kẹt dưới 2%

### Nguyên nhân 1: Sụp đổ đặc trưng ở Stage 2 (Feature Collapse)
Trong `pipeline/features.py` (dòng 498) và `main.py` (dòng 88-90):
```python
feature_cols = [
    "item_pop_log",  # [KEEP ONLY 1 FEATURE FOR SPEED]
]
```
Toàn bộ các đặc trưng quan trọng nhất của một hệ thống gợi ý hiện đại đều đã bị comment hoặc tắt:
- Word2Vec similarity giữa sản phẩm ứng viên và chuỗi mua gần nhất của user (`if False:` tại dòng 441).
- Độ tương đồng đồng xuất hiện (User-item co-occurrence: `cooc_max`, `cooc_mean`).
- Độ trung thành thương hiệu (`user_brand_count`, `brand_match`).
- Độ phù hợp danh mục cấp 4 (`cat_l4_match`).
- Tương quan giá tiền (`user_avg_spend`, `price_ratio`, `price_diff_abs`).
- Xu hướng tăng trưởng gần đây (`trend_7d`, `trend_30d`).

**Hậu quả**: LightGBM chỉ nhận 1 số thực duy nhất là độ phổ biến toàn sàn. Hai ứng viên: một món khách cực thích nhưng ít người mua, và một món tã lót đại trà bán chạy nhất sàn $\implies$ Model sẽ luôn đẩy món tã lót lên đầu cho mọi user. **Tính cá nhân hóa biến mất ở Stage 2.**

---

### Nguyên nhân 2: Bỏ phí điểm số cá nhân hóa của Stage 1
Ở Stage 1 (`pipeline/candidate_version4.py`), mô hình đã tính toán rất công phu:
$$\text{Score} = 0.4 \times \text{ALS} + 0.3 \times \text{BPR} + 0.2 \times \text{Item2Vec} + 0.1 \times \text{FAISS Content}$$
Tuy nhiên khi sang Stage 2:
- `candidates_df` xuất ra chỉ lưu `[customer_id, item_id]`, **vứt bỏ hoàn toàn cột điểm tổng hợp của Stage 1**.
- Model Stage 2 dự đoán lại từ đầu chỉ bằng `item_pop_log`.
- Lẽ ra điểm số từ Stage 1 (`retrieval_score`) phải là **feature số 1** đưa vào cho LightGBM học.

---

### Nguyên nhân 3: Cắt xén điểm số sai lệch (Score Clipping & Negative Thresholding)
Trong `pipeline/features.py` (dòng 530):
```python
scores = np.clip(scores, 0.0, 1.0)
```
Và trong `main.py` (dòng 183):
```python
SCORE_THRESHOLD = 0
df_chunk = df_chunk.filter(pl.col("pred_score") >= SCORE_THRESHOLD)
```
- `LGBMRanker` với hàm mất mát `lambdarank` sinh ra điểm logit thực (có thể âm, có thể dương, ví dụ `-3.2`, `+5.8`). Điểm số này chỉ mang ý nghĩa thứ tự (ranking margin), **không phải xác suất**.
- Lệnh `np.clip(..., 0.0, 1.0)` làm tất cả các item có điểm $> 1.0$ bị san phẳng về `1.0`, và $< 0.0$ bị san phẳng về `0.0`. Khi nhiều item cùng mang điểm `1.0` hoặc `0.0`, Polars `sort` sẽ sắp xếp ngẫu nhiên hoặc theo thứ tự đọc file $\implies$ **Phá vỡ hoàn toàn thứ hạng tinh chỉnh của ranker**.
- Lọc `pred_score >= 0` vô tình vứt bỏ nhiều item tiềm năng chỉ vì điểm raw logit của nó mang giá trị âm.

---

### Nguyên nhân 4: Bất đối xứng trong việc lọc lịch sử mua hàng (History Mismatch)
- Trong `pipeline/candidate_version4.py` (dòng 539-545):
  Bộ lọc sản phẩm đã mua `user_purchased_map` được quét từ `q_all_hist`. Nếu không truyền tham số đặc biệt, nó chỉ quét trong khoảng `q_hist` (thường là 120 ngày, ví dụ từ tháng 09/2024 đến 12/2024).
- Trong `pipeline/eval.py` (dòng 22-26):
  Hàm đánh giá quét toàn bộ file `data/table/purchase_data.parquet` **từ đầu lịch sử (hơn 1 năm)** để trừ vào `gt_set_new`.

**Kịch bản rò rỉ**: Khách hàng từng mua một bình sữa vào tháng 03/2024:
1. Stage 1 thấy bình sữa không nằm trong 120 ngày gần đây $\to$ coi là món mới $\to$ đưa vào Top 10.
2. Khi sang `eval.py`, bình sữa bị phát hiện đã mua trong quá khứ $\to$ gạt khỏi `gt_set_new`.
3. Dự đoán đó nhận **0 điểm**, làm lãng phí 1 vị trí đắt giá trong Top 10.

---

### Nguyên nhân 5: Tỷ lệ Cold-Start cao và chất lượng Fallback kém
- Dữ liệu thực tế cho thấy **31.58% khách hàng trong Ground Truth** (203.659 user) không hề có trong tập ứng viên Stage 1 (do không phát sinh giao dịch trong cửa sổ `q_hist`).
- Với nhóm này, pipeline chuyển sang Stage 3.5 Fallback (`get_advanced_fallback`) dùng xu hướng theo giới tính/vùng hoặc global trending.
- Đối với bài toán khám phá món mới, việc gợi ý 10 món trending chung chung chỉ đem lại HitRate $\approx 0.5\% - 1\%$, kéo tụt Precision trung bình toàn sàn xuống dưới 2%.

---

### Nguyên nhân 6: Debug User Truncation còn sót trong `main.py`
Tại `main.py` (dòng 78-81):
```python
# [DEBUG] Giới hạn 1000 users đầu tiên cho test nhanh
unique_users = df_candidates.select("customer_id").unique().head(1000)
df_candidates = df_candidates.join(unique_users, on="customer_id", how="inner")
```
Nếu chạy pipeline khi nhánh này còn hoạt động, chỉ duy nhất 1.000 khách hàng đầu tiên được chạy qua Stage 2. Hơn 643.000 khách hàng còn lại bị biến thành cold-start và nhận fallback đại trà.

---

## 4. Bảng tổng hợp nguyên nhân & Tác động lên Precision

```text
┌─────────────────────────────────────────────────────────────┐
│ 1. Bản chất Ground Truth: 36% user chỉ mua 1 món mới        │
│    -> Trần lý thuyết tối đa của Precision@10 chỉ là 32.7%   │
└──────────────────────────────┬──────────────────────────────┘
                               │
┌──────────────────────────────▼──────────────────────────────┐
│ 2. Stage 1 Candidates chỉ đạt Recall@10 = 21.1%              │
│    -> Trần Precision@10 của Stage 1 tối đa = 2.11%          │
└──────────────────────────────┬──────────────────────────────┘
                               │
┌──────────────────────────────▼──────────────────────────────┐
│ 3. Stage 2 (Reranker) bị Feature Collapse:                   │
│    - Chỉ dùng 1 feature item_pop_log                        │
│    - Vứt bỏ điểm số ALS / BPR / W2V từ Stage 1               │
│    - np.clip(0, 1) làm san phẳng điểm số                     │
│    - Lọc lệch lịch sử mua (120d vs 1 năm)                   │
│    -> Precision bị kéo tụt xuống mức 1.5% - 1.8%             │
└─────────────────────────────────────────────────────────────┘
```

---

## 5. Kế hoạch hành động cụ thể để nâng Precision@10 lên 4% – 8%

Để nâng gấp đôi hoặc gấp ba Precision@10 (tương đương đưa Recall@10 lên 40% – 60%), cần thực hiện theo 4 bước tối ưu có thứ tự ưu tiên:

### 🎯 Bước 1: Khắc phục ngay các lỗi nén điểm và đồng bộ lọc lịch sử (Dễ làm, hiệu quả ngay)
1. **Bỏ `np.clip(scores, 0.0, 1.0)`** trong `pipeline/features.py`. Giữ nguyên điểm số thực của LightGBM để bảo toàn thứ tự sắp xếp tuyệt đối.
2. **Bỏ `SCORE_THRESHOLD = 0`** trong `main.py`. Cho phép các item có điểm logit âm vẫn được xếp hạng đúng vị trí.
3. **Đồng bộ bộ lọc lịch sử**: Trong `pipeline/candidate_version4.py`, thiết lập `q_all_hist` quét toàn bộ lịch sử giao dịch (như `eval.py` đang làm), đảm bảo ứng viên được sinh ra là 100% món mới mà khách chưa từng mua từ trước đến nay.

### 🎯 Bước 2: Giữ lại điểm số Stage 1 làm Feature cho Stage 2 (Tăng ngay tính cá nhân hóa)
1. Sửa `candidate_version4.py` xuất thêm cột: `candidate_score` (điểm kết hợp của ALS, BPR, Item2Vec).
2. Đưa `candidate_score` và thứ hạng ứng viên (`candidate_rank`) vào `feature_cols` của `main.py` và `features.py`.
3. Khi Reranker có `candidate_score`, LightGBM sẽ không bị thoái hóa thành bộ lọc phổ biến đại trà nữa mà sẽ tôn trọng sở thích cá nhân của từng khách hàng.

### 🎯 Bước 3: Kích hoạt lại 5 nhóm Feature cốt lõi trong `pipeline/features.py`
Mở lại các đoạn code tính toán feature đã viết sẵn:
1. **`cooc_max`, `cooc_mean`**: Tương quan đồng xuất hiện giữa ứng viên và các món khách từng mua.
2. **`user_brand_count`, `brand_match`**: Tỷ lệ khách hàng từng mua nhãn hàng này trong quá khứ.
3. **`cat_l4_match`**: Khách hàng có thường xuyên mua danh mục sản phẩm này không.
4. **`price_ratio`**: Tỷ lệ giá món đồ so với mức chi tiêu trung bình của khách hàng (`price / user_avg_spend`).
5. **`w2v_sim_max`**: Độ tương đồng ngữ nghĩa Word2Vec giữa sản phẩm ứng viên và giỏ hàng gần nhất.

### 🎯 Bước 4: Tối ưu Negative Sampling ở Stage 2
- Hiện tại mô hình chỉ lấy hard negatives từ tập candidates với 1 feature. Khi có đầy đủ feature, hard negatives lấy từ candidates sẽ giúp LightGBM học được ranh giới tinh tế giữa: *"Món đồ phổ biến mà user không mua"* vs *"Món đồ thực sự phù hợp với user"*.

---

*Báo cáo được thực hiện dựa trên phân tích mã nguồn thực tế và kiểm chứng dữ liệu trực tiếp trong kho lưu trữ.*
