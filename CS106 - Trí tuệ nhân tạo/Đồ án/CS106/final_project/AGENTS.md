# AGENTS.md

## Bối cảnh dự án

Repository này là đồ án cuối kỳ môn Đồ họa Máy tính CS106. Dự án hiện thực một
web demo 3D tương tác tên **UIT Campus Explorer**, dựa trên đề bài trong
`Goi_Y_Do_An_DHMT.docx` và ứng dụng hiện có trong `webdemouit/`.

Đề bài yêu cầu một sản phẩm đồ họa 3D thể hiện các kiến thức cốt lõi: dựng hoặc
load mô hình 3D, phép chiếu/camera, phép biến đổi affine, ánh sáng, bóng đổ,
texture và có thể có animation hoặc mô phỏng chuyển động.

## Ứng dụng chính

- Thư mục app: `webdemouit/`
- Trang vào chính: `webdemouit/index.html`
- Logic chính: `webdemouit/src/main.js`
- Giao diện: `webdemouit/src/styles.css`
- Server local: `webdemouit/server.mjs`
- Tài nguyên 3D: `webdemouit/model/`

## Công nghệ sử dụng

- HTML, CSS, JavaScript ES modules
- Three.js để render WebGL và quản lý scene 3D
- postprocessing cho SSAO, bloom, god rays và tone mapping
- cannon-es cho physics/collision cơ bản
- Static server tự viết bằng Node.js

## Cách chạy

```powershell
cd webdemouit
npm install
npm run serve
```

Mở trình duyệt tại:

```text
http://localhost:4173
```

## Tóm tắt sản phẩm

**UIT Campus Explorer** là một demo tham quan khuôn viên UIT trong không gian 3D.
Ứng dụng load hai phiên bản GLB ngày/đêm của mô hình tòa nhà UIT, hỗ trợ chế độ
camera orbit và walkthrough, chuyển preset ánh sáng, đồng thời cung cấp các điều
khiển cho camera preset, exposure và auto-rotation.

Hiện thực hiện tại phù hợp tốt với yêu cầu đồ án:

- Load mô hình 3D có sẵn từ file: `Day.glb`, `Night.glb`
- Sử dụng perspective camera và điều khiển camera tương tác
- Áp dụng phép biến đổi affine cho scale, position, camera movement và bố cục scene
- Có ambient light, directional light, hemisphere light, moon light và đèn gắn theo model
- Có shadow và hiệu ứng hậu kỳ
- Sử dụng texture/material có sẵn trong model và tinh chỉnh material khi chạy
- Có hiệu ứng animation/motion như atmosphere, camera transition, day/night effect
  và chuyển động walkthrough

## Quy tắc vận hành cho agent

1. Giữ code dự án trong `webdemouit/`, trừ khi cập nhật tài liệu cấp root.
2. Không commit hoặc chỉnh sửa `node_modules/`.
3. Giữ các asset 3D dung lượng lớn trong `webdemouit/model/`.
4. Giữ nguyên static-server đơn giản hiện tại, trừ khi người dùng yêu cầu migrate
   sang framework khác.
5. Ưu tiên thay đổi JavaScript trực tiếp, tối thiểu; không thêm thư viện nếu không cần.
6. Khi đổi UI, cập nhật đồng bộ `index.html`, `src/styles.css` và logic liên quan
   trong `src/main.js`.
7. Khi đổi đường dẫn model hoặc asset, kiểm tra `MODEL_URLS` và MIME type trong server.
8. Sau khi đổi code, chạy `npm run serve` và kiểm tra thủ công tại
   `http://localhost:4173`.

## Bản đồ tài liệu

- `docs/overview/summary.md`: tổng quan dự án, mức độ đáp ứng đề bài và tóm tắt
  hiện thực hiện tại.
- `webdemouit/README.md`: hướng dẫn chạy local nhanh và danh sách chức năng.

## Ghi chú đã biết

- Ứng dụng hiện là demo 3D chạy trên trình duyệt, chưa phải bản đóng gói desktop.
- Đề bài yêu cầu các thư mục nộp như Source, Release, Readme và Doc. Repository
  hiện đang chứa phần source/demo; có thể cần đóng gói thêm trước khi nộp cuối kỳ.
