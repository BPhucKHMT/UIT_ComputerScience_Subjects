-- phpMyAdmin SQL Dump
-- version 5.2.1
-- https://www.phpmyadmin.net/
--
-- Host: 127.0.0.1
-- Generation Time: May 05, 2025 at 04:17 PM
-- Server version: 10.4.32-MariaDB
-- PHP Version: 8.2.12

SET SQL_MODE = "NO_AUTO_VALUE_ON_ZERO";
START TRANSACTION;
SET time_zone = "+00:00";


/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES utf8mb4 */;

--
-- Database: `quanlyhocsinh`
--

--
-- Dumping data for table `bctk_hocky`
--

INSERT INTO `bctk_hocky` (`MaBCTKHocKy`, `MaDanhSachLop`, `MaNamHoc`, `MaHocKy`, `SoLuongHS`, `SoLuongDat`, `TiLe`) VALUES
(1, 1, 1, 1, 30, 28, 0.93),
(2, 1, 1, 2, 30, 27, 0.9),
(3, 2, 1, 1, 28, 25, 0.89),
(4, 2, 1, 2, 28, 22, 0.79),
(5, 3, 2, 1, 32, 30, 0.94),
(6, 3, 2, 2, 32, 28, 0.88),
(7, 1, 3, 1, 30, 30, 1),
(8, 1, 3, 2, 30, 25, 0.83),
(9, 2, 3, 1, 28, 27, 0.96),
(10, 2, 3, 2, 28, 24, 0.86),
(11, 1, 1, 1, 30, 28, 0.93),
(12, 1, 1, 2, 30, 27, 0.9),
(13, 2, 1, 1, 28, 25, 0.89),
(14, 2, 1, 2, 28, 22, 0.79),
(15, 3, 2, 1, 32, 30, 0.94),
(16, 3, 2, 2, 32, 28, 0.88),
(17, 1, 3, 1, 30, 30, 1),
(18, 1, 3, 2, 30, 25, 0.83),
(19, 2, 3, 1, 28, 27, 0.96),
(20, 2, 3, 2, 28, 24, 0.86),
(21, 1, 1, 1, 30, 28, 0.93),
(22, 1, 1, 2, 30, 27, 0.9),
(23, 2, 1, 1, 28, 25, 0.89),
(24, 2, 1, 2, 28, 22, 0.79),
(25, 3, 2, 1, 32, 30, 0.94),
(26, 3, 2, 2, 32, 28, 0.88),
(27, 1, 3, 1, 30, 30, 1),
(28, 1, 3, 2, 30, 25, 0.83),
(29, 2, 3, 1, 28, 27, 0.96),
(30, 2, 3, 2, 28, 24, 0.86);

--
-- Dumping data for table `bctk_monhoc`
--

INSERT INTO `bctk_monhoc` (`MaBCTKMonHoc`, `MaNamHoc`, `MaMonHoc`, `MaHocKy`) VALUES
(1, 1, 1, 1),
(2, 1, 2, 2),
(3, 1, 3, 1),
(4, 2, 1, 2),
(5, 2, 2, 1),
(6, 2, 3, 2),
(7, 3, 1, 1),
(8, 3, 2, 2),
(9, 3, 3, 1),
(10, 1, 1, 2),
(11, 1, 1, 1),
(12, 1, 2, 2),
(13, 1, 3, 1),
(14, 2, 1, 2),
(15, 2, 2, 1),
(16, 2, 3, 2),
(17, 3, 1, 1),
(18, 3, 2, 2),
(19, 3, 3, 1),
(20, 1, 1, 2),
(21, 1, 1, 1),
(22, 1, 2, 2),
(23, 1, 3, 1),
(24, 2, 1, 2),
(25, 2, 2, 1),
(26, 2, 3, 2),
(27, 3, 1, 1),
(28, 3, 2, 2),
(29, 3, 3, 1),
(30, 1, 1, 2);

--
-- Dumping data for table `bdchitietmonhoc`
--

INSERT INTO `bdchitietmonhoc` (`MaBDCTMonHoc`, `MaBDMonHoc`, `MaLoaiKiemTra`, `DiemTPMonHoc`) VALUES
(1, 1, 1, 8.00),
(2, 2, 2, 7.00),
(3, 3, 3, 9.00),
(4, 1, 1, 7.00),
(5, 2, 2, 6.00),
(6, 3, 3, 8.00),
(7, 1, 2, 9.00),
(8, 2, 1, 8.00),
(9, 3, 1, 6.00),
(10, 1, 3, 10.00),
(11, 1, 1, 8.00),
(12, 2, 2, 7.00),
(13, 3, 3, 9.00),
(14, 1, 1, 7.00),
(15, 2, 2, 6.00),
(16, 3, 3, 8.00),
(17, 1, 2, 9.00),
(18, 2, 1, 8.00),
(19, 3, 1, 6.00),
(20, 1, 3, 10.00),
(21, 1, 1, 8.00),
(22, 2, 2, 7.00),
(23, 3, 3, 9.00),
(26, 3, 3, 8.00),
(27, 1, 2, 9.00),
(28, 2, 1, 8.00),
(29, 3, 1, 6.00),
(30, 1, 3, 10.00),
(107, 21, 1, 10.00),
(111, 21, 10, 7.50),
(112, 21, 2, 8.00),
(116, 21, 2, 10.00),
(117, 21, 3, 6.50),
(118, 21, 2, 10.00),
(119, 21, 3, 6.50);

--
-- Dumping data for table `bdmonhoc`
--

INSERT INTO `bdmonhoc` (`MaBDMonHoc`, `MaQuaTrinhHoc`, `MaMonHoc`, `DiemTBMonHoc`) VALUES
(21, 1, 1, 7.86),
(22, 1, 2, 7.00),
(23, 1, 3, 9.00),
(24, 2, 1, 6.00),
(25, 2, 2, 7.00),
(26, 2, 3, 8.00),
(27, 1, 1, 9.00),
(28, 1, 2, 7.00),
(29, 2, 1, 8.00),
(30, 2, 2, 9.00),
(31, 1, 1, 8.00),
(32, 1, 2, 7.00),
(33, 1, 3, 9.00),
(34, 2, 1, 6.00),
(35, 2, 2, 7.00),
(36, 2, 3, 8.00),
(37, 1, 1, 9.00),
(38, 1, 2, 7.00),
(39, 2, 1, 8.00),
(40, 2, 2, 9.00),
(41, 1, 1, 8.00),
(42, 1, 2, 7.00),
(43, 1, 3, 9.00),
(44, 2, 1, 6.00),
(45, 2, 2, 7.00),
(46, 2, 3, 8.00),
(47, 1, 1, 9.00),
(48, 1, 2, 7.00),
(49, 2, 1, 8.00),
(50, 2, 2, 9.00);

--
-- Dumping data for table `ctbctk_mon`
--

INSERT INTO `ctbctk_mon` (`MaCTBCTKMon`, `MaBCTKMonHoc`, `MaDanhSachLop`, `SoLuongHS`, `SoLuongDat`, `TiLe`) VALUES
(31, 1, 1, 30, 28, 0.93),
(32, 2, 2, 28, 25, 0.89),
(33, 3, 3, 32, 30, 0.94),
(34, 1, 1, 30, 27, 0.9),
(35, 2, 2, 28, 22, 0.79),
(36, 3, 3, 32, 31, 0.97),
(37, 1, 1, 30, 29, 0.97),
(38, 2, 2, 28, 26, 0.93),
(39, 3, 3, 32, 28, 0.88),
(40, 1, 1, 30, 30, 1);

--
-- Dumping data for table `ct_dsl`
--

INSERT INTO `ct_dsl` (`MaCT_DSL`, `MaDanhSachLop`, `MaHocSinh`) VALUES
(1, 1, 1),
(2, 1, 2),
(3, 1, 3),
(4, 2, 4),
(5, 2, 5),
(6, 2, 6),
(7, 3, 7),
(8, 3, 8),
(9, 3, 9),
(10, 1, 10),
(11, 1, 1),
(12, 1, 2),
(13, 1, 3),
(14, 2, 4),
(15, 2, 5),
(16, 2, 6),
(17, 3, 7),
(18, 3, 8),
(19, 3, 9),
(20, 1, 10),
(21, 1, 1),
(22, 1, 2),
(23, 1, 3),
(24, 2, 4),
(25, 2, 5),
(26, 2, 6),
(27, 3, 7),
(28, 3, 8),
(29, 3, 9),
(30, 4, 10),
(31, 1, 1),
(32, 1, 2),
(33, 1, 3),
(34, 2, 4),
(35, 2, 5),
(36, 2, 6),
(37, 3, 7),
(38, 3, 8),
(39, 4, 9);

--
-- Dumping data for table `danhsachlop`
--

INSERT INTO `danhsachlop` (`MaDanhSachLop`, `MaNamHoc`, `MaLop`, `SiSo`) VALUES
(1, 1, 1, 35),
(2, 1, 2, 33),
(3, 2, 3, 32),
(4, 3, 4, 32),
(5, 1, 1, 35),
(6, 1, 2, 30),
(7, 2, 3, 28),
(8, 2, 4, 32);

--
-- Dumping data for table `hocky`
--

INSERT INTO `hocky` (`MaHocKy`, `TenHocKy`) VALUES
(1, 'Học kỳ 1'),
(2, 'Học kỳ 2'),
(3, 'Học kỳ 1 l'),
(4, 'Học kỳ 2 l'),
(5, 'Học kỳ phụ'),
(6, 'Học kỳ phụ'),
(7, 'Học kỳ hè '),
(8, 'Học kỳ hè '),
(9, 'Học kỳ đặc'),
(10, 'Học kỳ đặc');

--
-- Dumping data for table `hocsinh`
--

INSERT INTO `hocsinh` (`MaHocSinh`, `HoTen`, `GioiTinh`, `NgaySinh`, `DiaChi`, `Email`) VALUES
(1, 'Nguyễn Văn An', 'Nam', '2005-03-15', '123 Đường Lê Lợi, Hà Nội', 'an.nguyen@example.com'),
(2, 'Trần Thị Bích', 'Nữ', '2006-07-22', '456 Đường Trần Hưng Đạo, TP.HCM', 'bich.tran@example.com'),
(3, 'Lê Minh Hoàng', 'Nam', '2005-11-05', '789 Đường Phan Chu Trinh, Đà Nẵng', 'hoang.le@example.com'),
(4, 'Phạm Thảo Vy', 'Nữ', '2007-01-10', '321 Đường Nguyễn Trãi, Huế', 'vy.pham@example.com'),
(5, 'Đỗ Anh Tuấn', 'Nam', '2005-05-30', '654 Đường Lý Thường Kiệt, Hà Nội', 'tuan.do@example.com'),
(6, 'Võ Ngọc Lan', 'Nữ', '2006-09-14', '987 Đường Hai Bà Trưng, Cần Thơ', 'lan.vo@example.com'),
(7, 'Bùi Quốc Khánh', 'Nam', '2005-12-01', '159 Đường Pasteur, Vũng Tàu', 'khanh.bui@example.com'),
(8, 'Hoàng Thị Kim', 'Nữ', '2006-04-18', '753 Đường Nguyễn Huệ, Nha Trang', 'kim.hoang@example.com'),
(9, 'Ngô Thanh Sơn', 'Nam', '2007-02-25', '852 Đường Phạm Văn Đồng, Hải Phòng', 'son.ngo@example.com'),
(10, 'Mai Phương Linh', 'Nữ', '2005-08-09', '147 Đường Cách Mạng Tháng 8, Đà Lạt', 'linh.mai@example.com'),
(11, 'Nguyễn Minh Khoa', 'Nam', '2006-02-05', '12 Đường Hai Bà Trưng, Hà Nội', 'khoa.nguyen@example.com'),
(12, 'Trần Thị Mai', 'Nữ', '2006-06-21', '45 Đường Lê Duẩn, Huế', 'mai.tran@example.com'),
(13, 'Lê Quang Huy', 'Nam', '2005-09-30', '67 Đường Nguyễn Huệ, Đà Nẵng', 'huy.le@example.com'),
(14, 'Phạm Ngọc Ánh', 'Nữ', '2007-01-18', '23 Đường Trần Phú, Hải Phòng', 'anh.pham@example.com'),
(15, 'Vũ Văn Lâm', 'Nam', '2006-10-10', '89 Đường CMT8, TP.HCM', 'lam.vu@example.com'),
(16, 'Đinh Thị Hoa', 'Nữ', '2006-08-15', '34 Đường Lý Tự Trọng, Đà Lạt', 'hoa.dinh@example.com'),
(17, 'Ngô Minh Tuấn', 'Nam', '2005-11-11', '56 Đường Nguyễn Trãi, Hà Nội', 'tuan.ngo@example.com'),
(18, 'Bùi Thị Hương', 'Nữ', '2006-05-05', '78 Đường Lê Lợi, Quảng Ninh', 'huong.bui@example.com'),
(19, 'Hoàng Anh Duy', 'Nam', '2006-07-07', '90 Đường Phan Bội Châu, TP.HCM', 'duy.hoang@example.com'),
(20, 'Tô Kim Yến', 'Nữ', '2006-12-12', '123 Đường Nguyễn Văn Linh, Đà Nẵng', 'yen.to@example.com');

--
-- Dumping data for table `khoi`
--

INSERT INTO `khoi` (`MaKhoi`, `TenKhoi`) VALUES
(1, 'Khối 6'),
(2, 'Khối 7'),
(3, 'Khối 8'),
(4, 'Khối 9'),
(5, 'Khối 10'),
(6, 'Khối 11'),
(7, 'Khối 12');

--
-- Dumping data for table `loaikiemtra`
--

INSERT INTO `loaikiemtra` (`MaLoaiKiemTra`, `TenLoaiKiemTra`, `HeSo`) VALUES
(1, 'Kiểm tra miệng', 1),
(2, 'Kiểm tra 15 phút', 1),
(3, 'Kiểm tra 1 tiết', 2),
(4, 'Thi học kỳ I', 3),
(5, 'Thi học kỳ II', 3),
(6, 'Bài tập về nhà', 1),
(7, 'Dự án nhóm', 2),
(8, 'Thuyết trình', 2),
(9, 'Kiểm tra nhanh', 1),
(10, 'Bài luận cuối kỳ', 3),
(11, 'Kiểm tra miệng', 1),
(12, 'Kiểm tra 15 phút', 1),
(13, 'Kiểm tra 1 tiết', 2),
(14, 'Thi học kỳ I', 3),
(15, 'Thi học kỳ II', 3),
(16, 'Bài tập về nhà', 1),
(17, 'Dự án nhóm', 2),
(18, 'Thuyết trình', 2),
(19, 'Kiểm tra nhanh', 1),
(20, 'Bài luận cuối kỳ', 3),
(21, 'Kiểm tra miệng', 1),
(22, 'Kiểm tra 15 phút', 1),
(23, 'Kiểm tra 1 tiết', 2),
(24, 'Thi học kỳ I', 3),
(25, 'Thi học kỳ II', 3),
(26, 'Bài tập về nhà', 1),
(27, 'Dự án nhóm', 2),
(28, 'Thuyết trình', 2),
(29, 'Kiểm tra nhanh', 1),
(30, 'Bài luận cuối kỳ', 3);

--
-- Dumping data for table `lop`
--

INSERT INTO `lop` (`MaLop`, `TenLop`, `MaKhoi`) VALUES
(1, '6A', 1),
(2, '6B', 1),
(3, '7A', 2),
(4, '7B', 2),
(5, '8A', 3),
(6, '8B', 3),
(7, '6C', 1),
(8, '7C', 2),
(9, '8C', 3),
(10, '6D', 1);

--
-- Dumping data for table `monhoc`
--

INSERT INTO `monhoc` (`MaMonHoc`, `TenMonHoc`, `HeSo`) VALUES
(1, 'Toán', 2),
(2, 'Vật Lý', 2),
(3, 'Hóa Học', 2),
(4, 'Sinh Học', 2),
(5, 'Ngữ Văn', 2),
(6, 'Lịch Sử', 1),
(7, 'Địa Lý', 1),
(8, 'Tiếng Anh', 2),
(9, 'Giáo Dục Công Dân', 1),
(10, 'Tin Học', 1),
(11, 'Thể Dục', 1),
(12, 'Âm Nhạc', 1),
(13, 'Mỹ Thuật', 1);

--
-- Dumping data for table `namhoc`
--

INSERT INTO `namhoc` (`MaNamHoc`, `TenNamHoc`, `Nam1`, `Nam2`) VALUES
(1, '2015-2016', '2015', '2016'),
(2, '2016-2017', '2016', '2017'),
(3, '2017-2018', '2017', '2018'),
(4, '2018-2019', '2018', '2019'),
(5, '2019-2020', '2019', '2020'),
(6, '2020-2021', '2020', '2021'),
(7, '2021-2022', '2021', '2022'),
(8, '2022-2023', '2022', '2023'),
(9, '2023-2024', '2023', '2024'),
(10, '2024-2025', '2024', '2025');

--
-- Dumping data for table `quatrinhhoc`
--

INSERT INTO `quatrinhhoc` (`MaQuaTrinhHoc`, `MaCT_DSL`, `MaHocKy`, `DiemTBHocKy`) VALUES
(1, 1, 1, 8),
(2, 2, 2, 7),
(3, 3, 1, 9),
(4, 1, 1, 7),
(5, 2, 2, 8),
(6, 3, 1, 6),
(7, 1, 1, 9),
(8, 2, 2, 6),
(9, 3, 1, 8),
(10, 1, 2, 7),
(11, 1, 1, 8),
(12, 2, 2, 7),
(13, 3, 1, 9),
(14, 1, 1, 7),
(15, 2, 2, 8),
(16, 3, 1, 6),
(17, 1, 1, 9),
(18, 2, 2, 6),
(19, 3, 1, 8),
(20, 1, 2, 7),
(21, 1, 1, 8),
(22, 2, 2, 7),
(23, 3, 1, 9),
(24, 1, 1, 7),
(25, 2, 2, 8),
(26, 3, 1, 6),
(27, 1, 1, 9),
(28, 2, 2, 6),
(29, 3, 1, 8),
(30, 1, 2, 7),
(41, 1, 1, 9),
(42, 2, 2, 7),
(43, 3, 1, 9),
(44, 4, 2, 7),
(45, 5, 1, 8),
(46, 6, 2, 8),
(47, 7, 1, 8),
(48, 8, 2, 9),
(49, 9, 1, 8),
(50, 10, 2, 9);

--
-- Dumping data for table `thamso`
--

INSERT INTO `thamso` (`TenThamSo`, `GiaTri`) VALUES
('DiemToiDa', 10),
('DiemToiThieu', 0),
('SiSoToiDa', 40),
('TuoiHocSinhToiDa', 20),
('TuoiHocSinhToiThieu', 15);
COMMIT;

/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
