# CS106 Lab04 - Three.js

Dự án demo 3D cơ bản sử dụng Three.js và Vite.

## Yêu cầu

- Node.js 18 trở lên (khuyến nghị Node.js 20 trở lên)
- npm

## Cài đặt

Chạy lệnh sau trong thư mục dự án:

```bash
npm install
```

## Chạy ở chế độ phát triển

```bash
npm run dev
```

Sau khi chạy, mở đường dẫn Vite hiển thị trong terminal (thường là http://localhost:5173).

## Build để nộp bài

```bash
npm run build
```

Kết quả build nằm trong thư mục dist/.

## Xem bản build trên máy local

```bash
npm run preview
```

## Đóng gói thành file `.exe` trên Windows

```bash
npm install
npm run dist:win
```

Sau khi chạy xong, `electron-builder` sẽ tạo file `.exe` dạng portable trong thư mục `dist/` hoặc thư mục output mà công cụ hiển thị trong terminal.
Nếu máy bạn báo lỗi liên quan đến symbolic link hoặc Windows code signing, hãy chạy lại trong PowerShell có quyền phù hợp hoặc giữ nguyên cấu hình hiện tại vì dự án đã tắt bước ký file `.exe` để giảm lỗi đóng gói.

## Cấu trúc file chính

- index.html: Điểm vào của ứng dụng.
- main.js: Code Three.js tạo scene, camera, renderer và object.
- electron-main.js: Main process của Electron để mở bản build trong cửa sổ desktop.
- package.json: Scripts chạy dự án và dependencies.

