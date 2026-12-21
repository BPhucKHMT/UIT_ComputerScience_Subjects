-- phpMyAdmin SQL Dump
-- version 5.2.1
-- https://www.phpmyadmin.net/
--
-- Máy chủ: 127.0.0.1:3306
-- Thời gian đã tạo: Th6 17, 2025 lúc 05:50 AM
-- Phiên bản máy phục vụ: 10.4.32-MariaDB
-- Phiên bản PHP: 8.2.12

SET SQL_MODE = "NO_AUTO_VALUE_ON_ZERO";
START TRANSACTION;
SET time_zone = "+00:00";


/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES utf8mb4 */;

--
-- Cơ sở dữ liệu: `quanlyhocsinh`
--

-- --------------------------------------------------------

--
-- Cấu trúc bảng cho bảng `bdchitietmonhoc`
--

CREATE TABLE `bdchitietmonhoc` (
  `MaBDCTMonHoc` int(11) NOT NULL,
  `MaBDMonHoc` int(11) DEFAULT NULL,
  `MaLoaiKiemTra` int(11) DEFAULT NULL,
  `DiemTPMonHoc` float DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Cấu trúc bảng cho bảng `bdmonhoc`
--

CREATE TABLE `bdmonhoc` (
  `MaBDMonHoc` int(11) NOT NULL,
  `MaQuaTrinhHoc` int(11) DEFAULT NULL,
  `MaMonHoc` int(11) DEFAULT NULL,
  `DiemTBMonHoc` float DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Cấu trúc bảng cho bảng `chucnang`
--

CREATE TABLE `chucnang` (
  `MaChucNang` int(11) NOT NULL,
  `TenChucNang` varchar(100) DEFAULT NULL,
  `TenManHinhDuocLoad` varchar(50) NOT NULL,
  `MaNhomChucNang` int(11) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Cấu trúc bảng cho bảng `ct_dsl`
--

CREATE TABLE `ct_dsl` (
  `MaCT_DSL` int(11) NOT NULL,
  `MaDanhSachLop` int(11) DEFAULT NULL,
  `MaHocSinh` int(11) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Cấu trúc bảng cho bảng `danhsachlop`
--

CREATE TABLE `danhsachlop` (
  `MaDanhSachLop` int(11) NOT NULL,
  `MaNamHoc` int(11) DEFAULT NULL,
  `MaLop` int(11) DEFAULT NULL,
  `SiSo` int(11) DEFAULT 0
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Cấu trúc bảng cho bảng `hesodiem_namhoc`
--

CREATE TABLE `hesodiem_namhoc` (
  `MaNamHoc` int(11) NOT NULL,
  `MaMonHoc` int(11) NOT NULL,
  `MaLoaiKiemTra` int(11) NOT NULL,
  `HeSo` float DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Cấu trúc bảng cho bảng `hocky`
--

CREATE TABLE `hocky` (
  `MaHocKy` int(11) NOT NULL,
  `TenHocKy` varchar(10) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Cấu trúc bảng cho bảng `hocsinh`
--

CREATE TABLE `hocsinh` (
  `MaHocSinh` int(11) NOT NULL,
  `HoTen` varchar(50) NOT NULL,
  `GioiTinh` varchar(10) DEFAULT NULL,
  `NgaySinh` date DEFAULT NULL,
  `DiaChi` varchar(100) DEFAULT NULL,
  `Email` varchar(100) DEFAULT NULL,
  `TinhTrang` varchar(20) DEFAULT 'ConHoc'
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Cấu trúc bảng cho bảng `khoi`
--

CREATE TABLE `khoi` (
  `MaKhoi` int(11) NOT NULL,
  `TenKhoi` varchar(50) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Cấu trúc bảng cho bảng `loaikiemtra`
--

CREATE TABLE `loaikiemtra` (
  `MaLoaiKiemTra` int(11) NOT NULL,
  `TenLoaiKiemTra` varchar(255) NOT NULL,
  `HeSo` int(11) DEFAULT 1
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Cấu trúc bảng cho bảng `lop`
--

CREATE TABLE `lop` (
  `MaLop` int(11) NOT NULL,
  `TenLop` varchar(50) NOT NULL,
  `MaKhoi` int(11) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Cấu trúc bảng cho bảng `monhoc`
--

CREATE TABLE `monhoc` (
  `MaMonHoc` int(11) NOT NULL,
  `TenMonHoc` varchar(50) NOT NULL,
  `HeSo` int(11) DEFAULT 1
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Cấu trúc bảng cho bảng `namhoc`
--

CREATE TABLE `namhoc` (
  `MaNamHoc` int(11) NOT NULL,
  `TenNamHoc` varchar(20) NOT NULL,
  `Nam1` varchar(4) DEFAULT NULL,
  `Nam2` varchar(4) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Cấu trúc bảng cho bảng `namhoc_loaikiemtra`
--

CREATE TABLE `namhoc_loaikiemtra` (
  `MaNamHoc` int(11) NOT NULL,
  `MaLoaiKiemTra` int(11) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Cấu trúc bảng cho bảng `namhoc_monhoc`
--

CREATE TABLE `namhoc_monhoc` (
  `MaNamHoc` int(11) NOT NULL,
  `MaMonHoc` int(11) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Cấu trúc bảng cho bảng `nguoidung`
--

CREATE TABLE `nguoidung` (
  `TenDangNhap` varchar(50) NOT NULL,
  `MatKhau` varchar(255) NOT NULL,
  `MaNhom` int(11) DEFAULT NULL,
  `SoDienThoai` varchar(20) DEFAULT NULL,
  `HoTen` int(11) NOT NULL,
  `Avatar` varchar(250) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Cấu trúc bảng cho bảng `nhomnguoidung`
--

CREATE TABLE `nhomnguoidung` (
  `MaNhom` int(11) NOT NULL,
  `TenNhom` varchar(50) DEFAULT NULL,
  `MoTa` varchar(255) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Cấu trúc bảng cho bảng `phanquyen`
--

CREATE TABLE `phanquyen` (
  `MaNhom` int(11) NOT NULL,
  `MaChucNang` int(11) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Cấu trúc bảng cho bảng `quatrinhhoc`
--

CREATE TABLE `quatrinhhoc` (
  `MaQuaTrinhHoc` int(11) NOT NULL,
  `MaCT_DSL` int(11) DEFAULT NULL,
  `MaHocKy` int(11) DEFAULT NULL,
  `DiemTBHocKy` float DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Cấu trúc bảng cho bảng `thamso_namhoc`
--

CREATE TABLE `thamso_namhoc` (
  `TenThamSo` varchar(100) NOT NULL,
  `MaNamHoc` int(11) NOT NULL,
  `GiaTri` varchar(255) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Chỉ mục cho các bảng đã đổ
--

--
-- Chỉ mục cho bảng `bdchitietmonhoc`
--
ALTER TABLE `bdchitietmonhoc`
  ADD PRIMARY KEY (`MaBDCTMonHoc`),
  ADD KEY `MaBDMonHoc` (`MaBDMonHoc`),
  ADD KEY `MaLoaiKiemTra` (`MaLoaiKiemTra`);

--
-- Chỉ mục cho bảng `bdmonhoc`
--
ALTER TABLE `bdmonhoc`
  ADD PRIMARY KEY (`MaBDMonHoc`),
  ADD KEY `MaQuaTrinhHoc` (`MaQuaTrinhHoc`),
  ADD KEY `MaMonHoc` (`MaMonHoc`);

--
-- Chỉ mục cho bảng `chucnang`
--
ALTER TABLE `chucnang`
  ADD PRIMARY KEY (`MaChucNang`);

--
-- Chỉ mục cho bảng `ct_dsl`
--
ALTER TABLE `ct_dsl`
  ADD PRIMARY KEY (`MaCT_DSL`),
  ADD KEY `MaDanhSachLop` (`MaDanhSachLop`),
  ADD KEY `MaHocSinh` (`MaHocSinh`);

--
-- Chỉ mục cho bảng `danhsachlop`
--
ALTER TABLE `danhsachlop`
  ADD PRIMARY KEY (`MaDanhSachLop`),
  ADD KEY `MaNamHoc` (`MaNamHoc`),
  ADD KEY `MaLop` (`MaLop`);

--
-- Chỉ mục cho bảng `hesodiem_namhoc`
--
ALTER TABLE `hesodiem_namhoc`
  ADD PRIMARY KEY (`MaNamHoc`,`MaMonHoc`,`MaLoaiKiemTra`),
  ADD KEY `MaMonHoc` (`MaMonHoc`),
  ADD KEY `MaLoaiKiemTra` (`MaLoaiKiemTra`);

--
-- Chỉ mục cho bảng `hocky`
--
ALTER TABLE `hocky`
  ADD PRIMARY KEY (`MaHocKy`);

--
-- Chỉ mục cho bảng `hocsinh`
--
ALTER TABLE `hocsinh`
  ADD PRIMARY KEY (`MaHocSinh`);

--
-- Chỉ mục cho bảng `khoi`
--
ALTER TABLE `khoi`
  ADD PRIMARY KEY (`MaKhoi`);

--
-- Chỉ mục cho bảng `loaikiemtra`
--
ALTER TABLE `loaikiemtra`
  ADD PRIMARY KEY (`MaLoaiKiemTra`);

--
-- Chỉ mục cho bảng `lop`
--
ALTER TABLE `lop`
  ADD PRIMARY KEY (`MaLop`),
  ADD KEY `MaKhoi` (`MaKhoi`);

--
-- Chỉ mục cho bảng `monhoc`
--
ALTER TABLE `monhoc`
  ADD PRIMARY KEY (`MaMonHoc`);

--
-- Chỉ mục cho bảng `namhoc`
--
ALTER TABLE `namhoc`
  ADD PRIMARY KEY (`MaNamHoc`);

--
-- Chỉ mục cho bảng `namhoc_loaikiemtra`
--
ALTER TABLE `namhoc_loaikiemtra`
  ADD PRIMARY KEY (`MaNamHoc`,`MaLoaiKiemTra`),
  ADD KEY `MaLoaiKiemTra` (`MaLoaiKiemTra`);

--
-- Chỉ mục cho bảng `namhoc_monhoc`
--
ALTER TABLE `namhoc_monhoc`
  ADD PRIMARY KEY (`MaNamHoc`,`MaMonHoc`),
  ADD KEY `MaMonHoc` (`MaMonHoc`);

--
-- Chỉ mục cho bảng `nguoidung`
--
ALTER TABLE `nguoidung`
  ADD PRIMARY KEY (`TenDangNhap`);

--
-- Chỉ mục cho bảng `nhomnguoidung`
--
ALTER TABLE `nhomnguoidung`
  ADD PRIMARY KEY (`MaNhom`);

--
-- Chỉ mục cho bảng `phanquyen`
--
ALTER TABLE `phanquyen`
  ADD PRIMARY KEY (`MaNhom`,`MaChucNang`);

--
-- Chỉ mục cho bảng `quatrinhhoc`
--
ALTER TABLE `quatrinhhoc`
  ADD PRIMARY KEY (`MaQuaTrinhHoc`),
  ADD KEY `MaCT_DSL` (`MaCT_DSL`),
  ADD KEY `MaHocKy` (`MaHocKy`);

--
-- Chỉ mục cho bảng `thamso_namhoc`
--
ALTER TABLE `thamso_namhoc`
  ADD PRIMARY KEY (`TenThamSo`,`MaNamHoc`),
  ADD KEY `MaNamHoc` (`MaNamHoc`);

--
-- AUTO_INCREMENT cho các bảng đã đổ
--

--
-- AUTO_INCREMENT cho bảng `bdchitietmonhoc`
--
ALTER TABLE `bdchitietmonhoc`
  MODIFY `MaBDCTMonHoc` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT cho bảng `bdmonhoc`
--
ALTER TABLE `bdmonhoc`
  MODIFY `MaBDMonHoc` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT cho bảng `chucnang`
--
ALTER TABLE `chucnang`
  MODIFY `MaChucNang` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT cho bảng `ct_dsl`
--
ALTER TABLE `ct_dsl`
  MODIFY `MaCT_DSL` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT cho bảng `danhsachlop`
--
ALTER TABLE `danhsachlop`
  MODIFY `MaDanhSachLop` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT cho bảng `hocky`
--
ALTER TABLE `hocky`
  MODIFY `MaHocKy` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT cho bảng `hocsinh`
--
ALTER TABLE `hocsinh`
  MODIFY `MaHocSinh` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT cho bảng `khoi`
--
ALTER TABLE `khoi`
  MODIFY `MaKhoi` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT cho bảng `loaikiemtra`
--
ALTER TABLE `loaikiemtra`
  MODIFY `MaLoaiKiemTra` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT cho bảng `lop`
--
ALTER TABLE `lop`
  MODIFY `MaLop` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT cho bảng `monhoc`
--
ALTER TABLE `monhoc`
  MODIFY `MaMonHoc` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT cho bảng `namhoc`
--
ALTER TABLE `namhoc`
  MODIFY `MaNamHoc` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT cho bảng `nhomnguoidung`
--
ALTER TABLE `nhomnguoidung`
  MODIFY `MaNhom` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT cho bảng `quatrinhhoc`
--
ALTER TABLE `quatrinhhoc`
  MODIFY `MaQuaTrinhHoc` int(11) NOT NULL AUTO_INCREMENT;

--
-- Các ràng buộc cho các bảng đã đổ
--

--
-- Các ràng buộc cho bảng `bdchitietmonhoc`
--
ALTER TABLE `bdchitietmonhoc`
  ADD CONSTRAINT `bdchitietmonhoc_ibfk_1` FOREIGN KEY (`MaBDMonHoc`) REFERENCES `bdmonhoc` (`MaBDMonHoc`),
  ADD CONSTRAINT `bdchitietmonhoc_ibfk_2` FOREIGN KEY (`MaLoaiKiemTra`) REFERENCES `loaikiemtra` (`MaLoaiKiemTra`);

--
-- Các ràng buộc cho bảng `bdmonhoc`
--
ALTER TABLE `bdmonhoc`
  ADD CONSTRAINT `bdmonhoc_ibfk_1` FOREIGN KEY (`MaQuaTrinhHoc`) REFERENCES `quatrinhhoc` (`MaQuaTrinhHoc`),
  ADD CONSTRAINT `bdmonhoc_ibfk_2` FOREIGN KEY (`MaMonHoc`) REFERENCES `monhoc` (`MaMonHoc`);

--
-- Các ràng buộc cho bảng `ct_dsl`
--
ALTER TABLE `ct_dsl`
  ADD CONSTRAINT `ct_dsl_ibfk_1` FOREIGN KEY (`MaDanhSachLop`) REFERENCES `danhsachlop` (`MaDanhSachLop`),
  ADD CONSTRAINT `ct_dsl_ibfk_2` FOREIGN KEY (`MaHocSinh`) REFERENCES `hocsinh` (`MaHocSinh`);

--
-- Các ràng buộc cho bảng `danhsachlop`
--
ALTER TABLE `danhsachlop`
  ADD CONSTRAINT `danhsachlop_ibfk_1` FOREIGN KEY (`MaNamHoc`) REFERENCES `namhoc` (`MaNamHoc`),
  ADD CONSTRAINT `danhsachlop_ibfk_2` FOREIGN KEY (`MaLop`) REFERENCES `lop` (`MaLop`);

--
-- Các ràng buộc cho bảng `hesodiem_namhoc`
--
ALTER TABLE `hesodiem_namhoc`
  ADD CONSTRAINT `hesodiem_namhoc_ibfk_1` FOREIGN KEY (`MaNamHoc`) REFERENCES `namhoc` (`MaNamHoc`),
  ADD CONSTRAINT `hesodiem_namhoc_ibfk_2` FOREIGN KEY (`MaMonHoc`) REFERENCES `monhoc` (`MaMonHoc`),
  ADD CONSTRAINT `hesodiem_namhoc_ibfk_3` FOREIGN KEY (`MaLoaiKiemTra`) REFERENCES `loaikiemtra` (`MaLoaiKiemTra`);

--
-- Các ràng buộc cho bảng `lop`
--
ALTER TABLE `lop`
  ADD CONSTRAINT `lop_ibfk_1` FOREIGN KEY (`MaKhoi`) REFERENCES `khoi` (`MaKhoi`);

--
-- Các ràng buộc cho bảng `namhoc_loaikiemtra`
--
ALTER TABLE `namhoc_loaikiemtra`
  ADD CONSTRAINT `namhoc_loaikiemtra_ibfk_1` FOREIGN KEY (`MaNamHoc`) REFERENCES `namhoc` (`MaNamHoc`),
  ADD CONSTRAINT `namhoc_loaikiemtra_ibfk_2` FOREIGN KEY (`MaLoaiKiemTra`) REFERENCES `loaikiemtra` (`MaLoaiKiemTra`);

--
-- Các ràng buộc cho bảng `namhoc_monhoc`
--
ALTER TABLE `namhoc_monhoc`
  ADD CONSTRAINT `namhoc_monhoc_ibfk_1` FOREIGN KEY (`MaNamHoc`) REFERENCES `namhoc` (`MaNamHoc`),
  ADD CONSTRAINT `namhoc_monhoc_ibfk_2` FOREIGN KEY (`MaMonHoc`) REFERENCES `monhoc` (`MaMonHoc`);

--
-- Các ràng buộc cho bảng `quatrinhhoc`
--
ALTER TABLE `quatrinhhoc`
  ADD CONSTRAINT `quatrinhhoc_ibfk_1` FOREIGN KEY (`MaCT_DSL`) REFERENCES `ct_dsl` (`MaCT_DSL`),
  ADD CONSTRAINT `quatrinhhoc_ibfk_2` FOREIGN KEY (`MaHocKy`) REFERENCES `hocky` (`MaHocKy`);

--
-- Các ràng buộc cho bảng `thamso_namhoc`
--
ALTER TABLE `thamso_namhoc`
  ADD CONSTRAINT `thamso_namhoc_ibfk_1` FOREIGN KEY (`MaNamHoc`) REFERENCES `namhoc` (`MaNamHoc`);
COMMIT;

/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
