# Kiến trúc hệ thống gợi ý sản phẩm

## 1. Phạm vi và mô hình kiến trúc

Hệ thống gợi ý sản phẩm cho khách hàng ConCung theo mô hình **truy hồi ứng viên → xếp hạng → bổ sung kết quả → đánh giá offline**. Mục tiêu đánh giá là *new-product discovery*: tìm sản phẩm khách hàng chưa mua trong lịch sử được sử dụng để đánh giá.

Đây là pipeline Python chạy theo lô trên một máy, với `main.py` là controller ở root, logic dùng lại trong package `pipeline/`, cấu hình trong `configs/`, và các thư mục `apps/`, `experiments/` và `artifacts/`. Streamlit là giao diện kiểm tra kết quả đã lưu; không phải API phục vụ suy luận trực tuyến. Tài liệu mô tả **mã đang được gọi**, không xem các baseline hoặc khối code bị vô hiệu hóa là chức năng đang hoạt động.

Lệnh cài đặt, chạy chương trình và quy ước đóng góp nằm trong [AGENTS.md](AGENTS.md).

Chạy dashboard từ thư mục gốc bằng `streamlit run apps/app.py` hoặc `streamlit run apps/app_simple.py`.

### Cây thư mục chính

```text
.
├── main.py                 # Điểm vào duy nhất
├── pipeline/               # config, retrieval, features, ranking, evaluation
│   ├── __init__.py         # Public pipeline interfaces
│   ├── config.py
│   ├── candidate_version4.py
│   ├── get_candidates.py
│   ├── features.py
│   ├── reranking.py
│   └── eval.py
├── configs/
│   └── params.json
├── apps/
├── experiments/
├── data/
└── artifacts/
```


## 2. Luồng dữ liệu tổng thể

```text
configs/params.json ── pipeline/config.py ── cửa sổ history / recent / val / test
                                  │
data/table/*.parquet ──────────────┤
                                  ▼
                              main.py
                                  │
          ┌───────────────────────┴────────────────────────┐
          ▼                                                ▼
pipeline/candidate_version4.py               pipeline/reranking.py
ALS / BPR / Item2Vec / content                   positive_sampling(val)
+ trending + MMR                                + hard negatives từ candidates
          │                                                │
candidates_stage1.parquet (artifacts/predictions/) ─────────────────────────┤
          │                                                ▼
          │                                     pipeline/features.py [train]
          │                                                │
          │                                     LightGBM LambdaRank
          │                                                │
lgbm_model.pkl (artifacts/models/)
          └───────────────────────┬────────────────────────┘
                                  ▼
                       pipeline/features.py [inference]
                                  │
temp_features_inference/*.parquet (artifacts/cache/)
                                  │
                       main.py: hợp nhất top-10
                                  │
               candidate_version4.get_advanced_fallback()
                                  │
final_submission.parquet (artifacts/predictions/) + result.json (artifacts/results/)
                                  │
                       pipeline/eval.py + ground truth
```

`apps/app.py` đọc Parquet kết quả để audit. `apps/app_simple.py` ưu tiên `artifacts/results/final_submission.json`, rồi fallback về `artifacts/results/result.json`.

## 3. Trách nhiệm và ranh giới module

| Module | Trách nhiệm hiện tại | Hợp đồng chính |
|---|---|---|
| [main.py](main.py) | Điều phối các giai đoạn, nạp/lưu model, giới hạn dữ liệu, tổng hợp kết quả | Điểm vào `main()`; đường dẫn tương đối theo working directory |
| [pipeline/config.py](pipeline/config.py) | Đọc JSON vào `AppConfig`, tạo biểu thức lọc thời gian | `load_config()`, `AppConfig.create_query_string()` |
| [pipeline/candidate_version4.py](pipeline/candidate_version4.py) | Truy hồi đa nguồn, lọc ứng viên, đa dạng hóa, fallback theo phân khúc | `get_candidates(transaction_lf, item_lf, q_hist, q_val, ...)`; trả cặp khách hàng–sản phẩm |
| [pipeline/features.py](pipeline/features.py) | Chuẩn bị lookup, tạo feature theo batch, ghi cache và chấm điểm | `generate_features(..., model=None, feature_cols=None)`; có model thì chạy inference |
| [pipeline/reranking.py](pipeline/reranking.py) | Lấy positive/hard negative, huấn luyện LambdaRank | `positive_sampling()`, `negative_sampling()`, `train_model()` |
| [pipeline/eval.py](pipeline/eval.py) | Đánh giá thứ hạng theo ground truth và lịch sử mua | `evaluate(df_final, k=10, ...)` |
| [apps/app.py](apps/app.py), [apps/app_simple.py](apps/app_simple.py) | Hiển thị dữ liệu và đối chiếu gợi ý với thực tế | Đọc artifact, dùng cache của Streamlit và trạng thái phiên |

`main.py` import các module qua package **`pipeline`** (đặc biệt `pipeline.candidate_version4`), không import `get_candidates` cho retrieval chính. [pipeline/get_candidates.py](pipeline/get_candidates.py) hiện là bản trùng của module truy hồi; sửa riêng file này không đổi pipeline chính. [experiments/candidate_version3.py](experiments/candidate_version3.py), [experiments/reranking_lasso.py](experiments/reranking_lasso.py), [experiments/reranking_logistic.py](experiments/reranking_logistic.py) là các baseline thay thế.

### Import pattern

The root controller keeps the entrypoint stable while importing pipeline stages through the package:

```python
from pipeline.config import load_config
import pipeline.candidate_version4 as gc_module
import pipeline.features as feat
import pipeline.reranking as rank
import pipeline.eval as eval_module
```

## 4. Dữ liệu và cửa sổ thời gian

### Đầu vào và schema liên giai đoạn

- `data/table/purchase_data.parquet`: giao dịch, gồm `customer_id`, `item_id` và các thành phần ngày. `main.py` ghép `created_year`, `created_month`, `created_day` thành `created_date`.
- `data/table/item_data.parquet`: catalog, trạng thái bán và thuộc tính phục vụ truy hồi/lọc.
- `data/table/user_data.parquet`: khách hàng và thông tin phân khúc phục vụ fallback.
- `data/final_groundtruth.pkl`: ground truth cho đánh giá chính; `pipeline/eval.py` đọc bằng Pandas và chuyển sang Polars.

| Dữ liệu giữa các bước | Cột cần giữ |
|---|---|
| Candidates | `customer_id`, `item_id` |
| Mẫu huấn luyện | Hai ID, `target`, các feature được chọn |
| Chunk inference hiện tại | Hai ID, `item_pop_log`, `pred_score` |
| Kết quả Parquet sau tổng hợp | `customer_id`, `item_id`, `pred_score` |
| JSON xuất bởi pipeline | Object ánh xạ customer ID thành danh sách item ID |

Dtype của ID phải tương thích khi join/concat; các điểm chuyển sang chuỗi cần nhất quán với ground truth. Nhóm huấn luyện LightGBM phải tương ứng với các hàng khách hàng liên tiếp. `train_model()` sắp xếp theo `customer_id` trước khi tạo kích thước nhóm.

### Cách chia thời gian

Với `A = anchor_date`, `T = A - len_test`, `V = T - len_val`, `R = V - len_recent`, `H = R - len_hist`, [pipeline/config.py](pipeline/config.py) tạo:

| Cửa sổ | Khoảng ngày |
|---|---|
| `test` | `(T, A]` |
| `val` | `(V, T]` |
| `recent` | `(R, V]` |
| `history` | `(H, V]` — bao gồm `recent` |

Các cửa sổ không đồng nghĩa mọi helper đều chỉ đọc history: trending trong `get_candidates()` dùng `q_hist OR q_val`. Khi đánh giá thay đổi mô hình, cần kiểm tra nguồn dữ liệu và cutoff của từng bước để tránh rò rỉ dữ liệu validation.

## 5. Truy hồi, huấn luyện và suy luận

### Truy hồi ứng viên

`pipeline/candidate_version4.py` tạo ma trận tương tác có suy giảm theo thời gian, huấn luyện ALS/BPR, xây Item2Vec và tương đồng nội dung bằng FAISS. Điểm truy hồi kết hợp bốn nguồn với trọng số lần lượt `0.4 / 0.3 / 0.2 / 0.1`; đây không phải xác suất đã hiệu chỉnh.

Ứng viên được lọc triệt để theo toàn bộ lịch sử năm 2024 thông qua `q_all_hist` (từ `2024-01-01` đến `2024-12-31`) với `include_repeat=False`, triệt tiêu hoàn toàn hiện tượng rò rỉ đồ cũ và thu hồi hơn 512.000 vị trí gợi ý bị lãng phí. Ngoài ALS/BPR/Item2Vec, hệ thống bổ sung Category Trending Discovery theo ngành hàng yêu thích của khách hàng.

### Huấn luyện reranker

Positive lấy từ các giao dịch món mới trong cửa sổ validation; hard negative lấy từ candidates sau anti-join với positive.

Mô hình mặc định là `LGBMRanker` với objective `lambdarank`. Bộ đặc trưng huấn luyện gồm 10 feature đa nguồn kết hợp:
1. `candidate_score`: Điểm truy hồi tổng hợp từ Stage 1.
2. `candidate_rank`: Thứ hạng truy hồi từ Stage 1.
3. `user_brand_count` & `brand_match`: Tần suất và độ trung thành thương hiệu của khách hàng.
4. `user_cat_count` & `cat_match`: Mức độ gắn kết danh mục sản phẩm của khách hàng.
5. `inferred_baby_age`: Độ tuổi suy luận của bé theo tháng (kết hợp `account_age_days` từ `user_data.parquet` và tiến trình giao dịch).
6. `age_diff_months`: Độ lệch tuổi giữa bé và phân khúc lứa tuổi của sản phẩm.
7. `age_match`: Nhãn chỉ báo khớp lứa tuổi (1 nếu lệch $\le 4$ tháng hoặc sản phẩm dùng chung).
8. `item_pop_log`: Logarithm độ phổ biến toàn sàn.

### Suy luận và lọc đa dạng hóa

`pipeline.features.generate_features()` xử lý batch 200.000 hàng. Điểm dự đoán giữ nguyên giá trị logit thực (bỏ `np.clip(0, 1)`) để bảo toàn thứ tự xếp hạng của ranker; ngưỡng lọc `SCORE_THRESHOLD = -999999.0`.

Giai đoạn chọn Top 10 áp dụng **Brand Diversity Deduplication**: mỗi thương hiệu chỉ được chiếm tối đa 2 vị trí trong danh sách Top 10 của mỗi khách hàng, tránh lãng phí nhiều vị trí cho các biến thể cùng loại.

Đánh giá trên toàn bộ 644.970 khách hàng của `final_groundtruth.pkl`:
- Số món mới đoán trúng (Hits): Tăng từ **85.489 lên 104.108 món (+21.8%)**.
- Precision@10 (Món mới): Tăng từ **1.4869% lên 1.8108% (+21.8%)**.
- Recall@10 (Món mới): Tăng từ **4.1553% lên 6.0632% (+45.9%)**.
- NDCG@10 (Món mới): Tăng từ **3.6283% lên 4.0078% (+10.5%)**.
## 6. Artifact, cache và trạng thái

| Artifact | Cách sử dụng |
|---|---|
| `artifacts/predictions/candidates_stage1.parquet` | Nếu có thì đọc lại; nếu không thì truy hồi mới |
| `artifacts/models/lgbm_model.pkl` | Nếu có thì nạp model; nếu không thì huấn luyện |
| `temp_candidates/` | Thư mục truy hồi theo batch; `get_candidates()` xóa và tạo lại khi bắt đầu |
| `artifacts/cache/temp_features_train/` | Feature huấn luyện; `main.py` xóa cache cũ trước khi tạo và dọn sau khi train |
| `artifacts/cache/temp_features_inference/` | Chunk feature/điểm; được tái sử dụng giữa các lần chạy |
| `_SUCCESS` trong thư mục feature | Có marker thì bỏ qua toàn bộ bước tạo feature; chưa có marker vẫn bỏ qua các chunk đã tồn tại |
| `artifacts/cache/temp_top10_chunks/` | Kết quả top-10 trung gian; tạo lại và dọn trong giai đoạn inference |
| `artifacts/predictions/final_submission.parquet`, `artifacts/results/result.json` | Kết quả cuối; được ghi trực tiếp bởi pipeline |

Cache dựa trên **sự tồn tại của file**, không có fingerprint dữ liệu/config/model. Thay cutoff, candidates, feature hoặc model có thể khiến cache inference không còn hợp lệ. Các lần chạy dùng chung đường dẫn cũng có thể ghi đè/xóa dữ liệu của nhau; đây không phải kho artifact có version hoặc cơ chế giao dịch.

Ngoài cache trên đĩa, module có lazy scan ở cấp global; `generate_features()` còn bổ sung `cfg.q_recent` nếu thiếu. Vì vậy config không hoàn toàn bất biến. Giao diện giữ lựa chọn khách hàng trong Streamlit session state; `apps/app.py` dùng khóa `current_user_id`.

## 7. Đánh giá và giao diện audit

`pipeline.eval.evaluate()` sắp xếp dự đoán theo điểm, lấy top-K và **inner join** với ground truth. Với mỗi khách hàng giao nhau, hàm trừ sản phẩm lịch sử khỏi ground truth và bỏ qua người không còn món mới. Precision@K, Recall@K, NDCG@K vì vậy chỉ phản ánh tập khách hàng này, không trực tiếp đo độ phủ toàn bộ khách hàng.

Nếu lịch sử thiếu hoặc đọc lỗi, bộ lọc discovery không còn đầy đủ; cần kiểm tra log trước khi so sánh metrics. Ground truth không đọc được có thể làm hàm trả dict rỗng thay vì ném lỗi.

- [test_step_1.py](test_step_1.py): đánh giá recall của candidates; cần dữ liệu, có thể tạo artifact lớn.
- [notebook/check_groundtruth_availability.ipynb](notebook/check_groundtruth_availability.ipynb): kiểm tra khả năng bán của sản phẩm trong ground truth.
- [notebook/check_date_item.ipynb](notebook/check_date_item.ipynb): kiểm tra quan hệ thời gian giữa sản phẩm và giao dịch.
- `apps/app.py` dùng `data/groundtruth.pkl` và nạp `artifacts/models/lgbm_model.pkl` trước; bảng feature importance hỗ trợ cả LightGBM và model tuyến tính.
- `apps/app_simple.py` dùng `data/final_groundtruth.pkl` và đọc JSON trong `artifacts/results/`.

Hiện không có bộ unit test/coverage/CI được cấu hình. Metrics offline và dashboard là công cụ kiểm tra, không thay thế kiểm thử schema, thứ hạng, tính hợp lệ của sản phẩm và vòng đời cache.

## 8. Ràng buộc vận hành và giới hạn hiện tại

- **Fresh run:** lời gọi `pipeline.candidate_version4.get_candidates()` trong `main.py` truyền đủ `transaction_lf`, `item_lf`, `q_hist` và `q_val`; nhánh không có cache candidates chạy theo hợp đồng hàm.
- **Phạm vi dữ liệu:** nhánh đọc candidates cache giới hạn 1.000 khách hàng. Fallback đọc bảng khách hàng nên không nên diễn giải kết quả cuối là một phép đánh giá reranker đầy đủ cho mọi khách hàng.
- **Resume:** `main.py` thông báo khi thấy kết quả cuối nhưng phần nạp lại đang bị comment; vẫn tiếp tục pipeline.
- **Lỗi:** nhiều bước bắt exception và in log; `main.py` bắt lỗi ngoài cùng. Exit code thành công không đủ chứng minh output đầy đủ hoặc mới.
- **Runtime:** Python, Polars/Pandas/NumPy, LightGBM, implicit, Gensim, SciPy và FAISS. Các gói chính được khai báo trong [requirements.txt](requirements.txt); cấu hình FAISS/CuPy phụ thuộc hệ điều hành và CUDA.
- **Tài nguyên:** xử lý đồng bộ; thư viện native cung cấp đa luồng/GPU. Không có hàng đợi phân tán hoặc scheduler. Batch và lazy scan giảm tải nhưng các bước collect và mô hình vẫn có thể dùng nhiều RAM.
- **Dữ liệu:** đường dẫn tương đối yêu cầu chạy từ root; pickle chỉ nên nạp từ nguồn tin cậy. Dữ liệu khách hàng và artifact lớn không phải thành phần cần tái tạo trong một thay đổi tài liệu.

Các giới hạn trên là mô tả hiện trạng để định hướng sửa đúng module, không phải đề xuất thêm service, framework hoặc thiết kế lại hệ thống.
