# Tổng quan dự án: UIT Campus Explorer

## Tóm tắt một dòng

**UIT Campus Explorer** là demo tham quan khuôn viên 3D tương tác chạy trên trình
duyệt, phục vụ đồ án cuối kỳ môn Đồ họa Máy tính CS106.

## Nguồn thông tin

Tài liệu này được khởi tạo dựa trên hai nguồn chính:

1. `Goi_Y_Do_An_DHMT.docx` — đề bài đồ án cuối kỳ.
2. `webdemouit/` — web demo 3D đã được hiện thực.

## Yêu cầu đề bài

Đề bài yêu cầu xây dựng một dự án đồ họa 3D thể hiện các nội dung cốt lõi sau:

- Render các khối hình cơ bản hoặc mô hình 3D được import.
- Load model có sẵn từ file.
- Sử dụng phép chiếu phối cảnh và điều khiển camera.
- Áp dụng các phép biến đổi affine như tịnh tiến, quay và tỉ lệ.
- Cho phép tương tác bằng chuột, bàn phím hoặc hành vi tự động.
- Hiện thực chiếu sáng, gồm ánh sáng môi trường, nguồn sáng điểm hoặc nguồn sáng
  định hướng và bóng đổ.
- Áp dụng texture mapping bằng ảnh bitmap hoặc texture/material có sẵn trên object.
- Có thể bổ sung animation hoặc mô phỏng chuyển động vật thể trong không gian 3D.

Bài nộp dự kiến gồm source code, thư viện sử dụng, bản release chạy được, README
hướng dẫn chạy và báo cáo đồ án.

## Hiện thực hiện tại

Ứng dụng hiện tại trong `webdemouit/` là một scene Three.js hoàn chỉnh để xem và
tham quan mô hình 3D khuôn viên Trường Đại học Công nghệ Thông tin.

### Chức năng chính

- Load hai mô hình GLB của khuôn viên:
  - `webdemouit/model/Day.glb`
  - `webdemouit/model/Night.glb`
- Cung cấp preset ánh sáng ngày/đêm.
- Hỗ trợ orbit camera, zoom, pan và auto-rotation.
- Hỗ trợ chế độ walkthrough/explore với bàn phím và mouse look.
- Có các camera preset: overview, close và top.
- Có thanh chỉnh exposure và bảng trạng thái UI theo thời gian thực.
- Sử dụng shadow, atmosphere dạng fog, hiệu ứng sky/lighting, bloom, SSAO, god rays
  và tone mapping.
- Sử dụng `cannon-es` cho physics/collision cơ bản trong explore mode.
- CSS responsive cho desktop và mobile.

## Kiến trúc thư mục

```text
final_project/
├── AGENTS.md
├── Goi_Y_Do_An_DHMT.docx
├── docs/
│   └── overview/
│       └── summary.md
└── webdemouit/
    ├── index.html
    ├── package.json
    ├── server.mjs
    ├── model/
    │   ├── Day.glb
    │   └── Night.glb
    └── src/
        ├── main.js
        └── styles.css
```

## Trách nhiệm từng file

| File | Vai trò |
| --- | --- |
| `webdemouit/index.html` | Khai báo canvas, top navigation, hero copy, controls và loading UI. |
| `webdemouit/src/main.js` | Tạo Three.js scene, load model, quản lý ánh sáng, camera, physics và render loop. |
| `webdemouit/src/styles.css` | Style giao diện 3D toàn màn hình, control dock, panel, responsive và trạng thái ngày/đêm. |
| `webdemouit/server.mjs` | Serve static file với MIME type cần thiết cho JS modules, GLB assets và ảnh. |
| `webdemouit/model/` | Lưu GLB và Blender model assets. |
| `webdemouit/README.md` | Hướng dẫn setup local nhanh và ghi chú chức năng. |

## Mức độ đáp ứng yêu cầu đồ án

| Nội dung đề bài | Bằng chứng hiện thực |
| --- | --- |
| Render model/object 3D | Three.js scene render các mô hình GLB khuôn viên được import. |
| Load model từ file | `Day.glb` và `Night.glb` được load từ `model/`. |
| Phép chiếu phối cảnh | Dùng `PerspectiveCamera` và nhiều camera preset. |
| Phép biến đổi affine | Model được scale, căn giữa, định vị; camera/scene có transition và transform. |
| Tương tác chuột/bàn phím | Orbit controls, button, range input, pointer look và keyboard movement. |
| Chiếu sáng | Có hemisphere, ambient, directional sunlight, moonlight và đèn theo night model. |
| Bóng đổ | Bật renderer shadow map và cấu hình mesh cast/receive shadow. |
| Texture/material | Dùng material/texture có sẵn trong GLB và tinh chỉnh material khi chạy. |
| Animation/motion | Auto-rotation, camera transition, atmospheric particles/effects và walkthrough movement. |

## Cách chạy

Từ thư mục `webdemouit/`:

```powershell
npm install
npm run serve
```

Sau đó mở:

```text
http://localhost:4173
```

## Dependencies

| Package | Vai trò |
| --- | --- |
| `three` | WebGL renderer, scene graph, camera, light, material và GLB loading. |
| `postprocessing` | SSAO, bloom, god rays, tone mapping và render composition. |
| `cannon-es` | Physics nhẹ cho walkthrough/collision behavior. |

## Mức độ sẵn sàng để nộp

Codebase hiện đã bao phủ nhiều yêu cầu chính của đồ án, đặc biệt là import model
3D, camera tương tác, ánh sáng, bóng đổ, texture/material và các hiệu ứng
animation/motion.

Trước khi nộp cuối kỳ, nên chuẩn bị thêm:

- Thư mục `Release/` chứa HTML/assets chạy được hoặc hướng dẫn static-server rõ ràng.
- File `Readme.txt` theo đúng định dạng yêu cầu nộp bài.
- Thư mục `Doc/` chứa báo cáo mô tả các kỹ thuật đồ họa đã hiện thực.
- Screenshot hoặc video demo ngắn cho day, night, orbit và explore mode.

## Ghi chú bảo trì cho agent sau này

- Không đưa asset model nhị phân dung lượng lớn vào tài liệu generated.
- Nếu đổi tên file model, cập nhật cả `src/main.js` và tài liệu.
- Nếu đổi UI controls, cập nhật `index.html`, `src/styles.css` và summary này.
- Nếu thêm bước đóng gói bài nộp, ghi rõ layout thư mục và lệnh chạy tại đây.
