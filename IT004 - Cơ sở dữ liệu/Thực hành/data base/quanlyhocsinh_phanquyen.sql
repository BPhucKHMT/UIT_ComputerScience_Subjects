-- phpMyAdmin SQL Dump
-- version 5.2.1
-- https://www.phpmyadmin.net/
--
-- Host: 127.0.0.1
-- Generation Time: Apr 29, 2025 at 06:55 PM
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

-- --------------------------------------------------------

--
-- Table structure for table `bctk_hocky`
--

CREATE TABLE `bctk_hocky` (
  `MaBCTKHocKy` int(11) NOT NULL,
  `MaDanhSachLop` int(11) NOT NULL,
  `MaNamHoc` int(11) NOT NULL,
  `MaHocKy` int(11) NOT NULL,
  `SoLuongHS` int(11) NOT NULL,
  `SoLuongDat` int(11) NOT NULL,
  `TiLe` float NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `bctk_monhoc`
--

CREATE TABLE `bctk_monhoc` (
  `MaBCTKMonHoc` int(11) NOT NULL,
  `MaNamHoc` int(11) NOT NULL,
  `MaMonHoc` int(11) NOT NULL,
  `MaHocKy` int(11) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `bdchitietmonhoc`
--

CREATE TABLE `bdchitietmonhoc` (
  `MaBDCTMonHoc` int(11) NOT NULL,
  `MaBDMonHoc` int(11) NOT NULL,
  `MaLoaiKiemTra` int(11) NOT NULL,
  `DiemTPMonHoc` int(11) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `bdmonhoc`
--

CREATE TABLE `bdmonhoc` (
  `MaBDMonHoc` int(11) NOT NULL,
  `MaQuaTrinhHoc` int(11) NOT NULL,
  `MaMonHoc` int(11) NOT NULL,
  `DiemTBMonHoc` int(11) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `chucnang`
--

CREATE TABLE `chucnang` (
  `MaChucNang` int(11) NOT NULL,
  `TenChucNang` varchar(50) NOT NULL,
  `TenManHinhDuocLoad` varchar(50) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `ctbctk_mon`
--

CREATE TABLE `ctbctk_mon` (
  `MaCTBCTKMon` int(11) NOT NULL,
  `MaBCTKMonHoc` int(11) NOT NULL,
  `MaDanhSachLop` int(11) NOT NULL,
  `SoLuongHS` int(11) NOT NULL,
  `SoLuongDat` int(11) NOT NULL,
  `TiLe` float NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `ct_dsl`
--

CREATE TABLE `ct_dsl` (
  `MaCT_DSL` int(11) NOT NULL,
  `MaDanhSachLop` int(11) NOT NULL,
  `MaHocSinh` int(11) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `danhsachlop`
--

CREATE TABLE `danhsachlop` (
  `MaDanhSachLop` int(11) NOT NULL,
  `MaNamHoc` int(11) NOT NULL,
  `MaLop` int(11) NOT NULL,
  `SiSo` int(11) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `hocky`
--

CREATE TABLE `hocky` (
  `MaHocKy` int(11) NOT NULL,
  `TenHocKy` varchar(10) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `hocsinh`
--

CREATE TABLE `hocsinh` (
  `MaHocSinh` int(11) NOT NULL,
  `HoTen` varchar(50) NOT NULL,
  `GioiTinh` varchar(50) NOT NULL,
  `NgaySinh` date NOT NULL,
  `DiaChi` varchar(100) NOT NULL,
  `Email` varchar(50) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `khoi`
--

CREATE TABLE `khoi` (
  `MaKhoi` int(11) NOT NULL,
  `TenKhoi` varchar(255) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `loaikiemtra`
--

CREATE TABLE `loaikiemtra` (
  `MaLoaiKiemTra` int(11) NOT NULL,
  `TenLoaiKiemTra` varchar(255) DEFAULT NULL,
  `HeSo` decimal(5,2) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `lop`
--

CREATE TABLE `lop` (
  `MaLop` int(11) NOT NULL,
  `TenLop` varchar(50) NOT NULL,
  `MaKhoi` int(11) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `monhoc`
--

CREATE TABLE `monhoc` (
  `MaMonHoc` int(11) NOT NULL,
  `TenMonHoc` varchar(50) NOT NULL,
  `HeSo` int(11) NOT NULL DEFAULT 1
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `namhoc`
--

CREATE TABLE `namhoc` (
  `MaNamHoc` int(11) NOT NULL,
  `TenNamHoc` varchar(10) NOT NULL,
  `Nam1` varchar(4) NOT NULL,
  `Nam2` varchar(4) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `nguoidung`
--

CREATE TABLE `nguoidung` (
  `TenDangNhap` varchar(50) NOT NULL,
  `MatKhau` varchar(50) NOT NULL,
  `MaNhom` int(11) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `nhomnguoidung`
--

CREATE TABLE `nhomnguoidung` (
  `MaNhom` int(11) NOT NULL,
  `TenNhom` varchar(50) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `phanquyen`
--

CREATE TABLE `phanquyen` (
  `MaNhom` int(11) NOT NULL,
  `MaChucNang` int(11) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `quatrinhhoc`
--

CREATE TABLE `quatrinhhoc` (
  `MaQuaTrinhHoc` int(11) NOT NULL,
  `MaCT_DSL` int(11) NOT NULL,
  `MaHocKy` int(11) NOT NULL,
  `DiemTBHocKy` int(11) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `thamso`
--

CREATE TABLE `thamso` (
  `TenThamSo` varchar(100) NOT NULL,
  `GiaTri` int(11) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Indexes for dumped tables
--

--
-- Indexes for table `bctk_hocky`
--
ALTER TABLE `bctk_hocky`
  ADD PRIMARY KEY (`MaBCTKHocKy`),
  ADD KEY `fk_bctkhocky_hocky` (`MaHocKy`),
  ADD KEY `fk_bctkhocky_namhoc` (`MaNamHoc`);

--
-- Indexes for table `bctk_monhoc`
--
ALTER TABLE `bctk_monhoc`
  ADD PRIMARY KEY (`MaBCTKMonHoc`),
  ADD KEY `fk_bctkmonhoc_namhoc` (`MaNamHoc`),
  ADD KEY `fk_bctkmonhoc_hocky` (`MaHocKy`),
  ADD KEY `fk_bctkmonhoc_monhoc` (`MaMonHoc`);

--
-- Indexes for table `bdchitietmonhoc`
--
ALTER TABLE `bdchitietmonhoc`
  ADD PRIMARY KEY (`MaBDCTMonHoc`),
  ADD KEY `fk_bdctmonhoc_bdmonhoc` (`MaBDMonHoc`),
  ADD KEY `fk_bdctmonhoc_loaikiemtra` (`MaLoaiKiemTra`);

--
-- Indexes for table `bdmonhoc`
--
ALTER TABLE `bdmonhoc`
  ADD PRIMARY KEY (`MaBDMonHoc`),
  ADD KEY `fk_bdmh_monhoc` (`MaMonHoc`),
  ADD KEY `fk_bdmh_qth` (`MaQuaTrinhHoc`);

--
-- Indexes for table `chucnang`
--
ALTER TABLE `chucnang`
  ADD PRIMARY KEY (`MaChucNang`);

--
-- Indexes for table `ctbctk_mon`
--
ALTER TABLE `ctbctk_mon`
  ADD PRIMARY KEY (`MaCTBCTKMon`),
  ADD KEY `fk_ctbctkmon_dslop` (`MaDanhSachLop`),
  ADD KEY `fk_ctbctkmon_bctkmh` (`MaBCTKMonHoc`);

--
-- Indexes for table `ct_dsl`
--
ALTER TABLE `ct_dsl`
  ADD PRIMARY KEY (`MaCT_DSL`),
  ADD KEY `fk_ctdsl_dsl` (`MaDanhSachLop`),
  ADD KEY `fk_ctdsl_hs` (`MaHocSinh`);

--
-- Indexes for table `danhsachlop`
--
ALTER TABLE `danhsachlop`
  ADD PRIMARY KEY (`MaDanhSachLop`),
  ADD KEY `fk_dslop_namhoc` (`MaNamHoc`),
  ADD KEY `fk_dslop_lop` (`MaLop`);

--
-- Indexes for table `hocky`
--
ALTER TABLE `hocky`
  ADD PRIMARY KEY (`MaHocKy`);

--
-- Indexes for table `hocsinh`
--
ALTER TABLE `hocsinh`
  ADD PRIMARY KEY (`MaHocSinh`);

--
-- Indexes for table `khoi`
--
ALTER TABLE `khoi`
  ADD PRIMARY KEY (`MaKhoi`);

--
-- Indexes for table `loaikiemtra`
--
ALTER TABLE `loaikiemtra`
  ADD PRIMARY KEY (`MaLoaiKiemTra`);

--
-- Indexes for table `lop`
--
ALTER TABLE `lop`
  ADD PRIMARY KEY (`MaLop`),
  ADD KEY `fk_lop_khoi` (`MaKhoi`);

--
-- Indexes for table `monhoc`
--
ALTER TABLE `monhoc`
  ADD PRIMARY KEY (`MaMonHoc`);

--
-- Indexes for table `namhoc`
--
ALTER TABLE `namhoc`
  ADD PRIMARY KEY (`MaNamHoc`);

--
-- Indexes for table `nguoidung`
--
ALTER TABLE `nguoidung`
  ADD PRIMARY KEY (`TenDangNhap`),
  ADD KEY `fk_nd_nhom` (`MaNhom`);

--
-- Indexes for table `nhomnguoidung`
--
ALTER TABLE `nhomnguoidung`
  ADD PRIMARY KEY (`MaNhom`);

--
-- Indexes for table `phanquyen`
--
ALTER TABLE `phanquyen`
  ADD KEY `fk_pq_chucnang` (`MaChucNang`),
  ADD KEY `fk_pq_nh` (`MaNhom`);

--
-- Indexes for table `quatrinhhoc`
--
ALTER TABLE `quatrinhhoc`
  ADD PRIMARY KEY (`MaQuaTrinhHoc`),
  ADD KEY `fk_qth_hocky` (`MaHocKy`),
  ADD KEY `fk_qth_ctdsl` (`MaCT_DSL`);

--
-- Indexes for table `thamso`
--
ALTER TABLE `thamso`
  ADD PRIMARY KEY (`TenThamSo`);

--
-- AUTO_INCREMENT for dumped tables
--

--
-- AUTO_INCREMENT for table `bctk_hocky`
--
ALTER TABLE `bctk_hocky`
  MODIFY `MaBCTKHocKy` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `bctk_monhoc`
--
ALTER TABLE `bctk_monhoc`
  MODIFY `MaBCTKMonHoc` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `bdchitietmonhoc`
--
ALTER TABLE `bdchitietmonhoc`
  MODIFY `MaBDCTMonHoc` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `bdmonhoc`
--
ALTER TABLE `bdmonhoc`
  MODIFY `MaBDMonHoc` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `ctbctk_mon`
--
ALTER TABLE `ctbctk_mon`
  MODIFY `MaCTBCTKMon` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `ct_dsl`
--
ALTER TABLE `ct_dsl`
  MODIFY `MaCT_DSL` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `danhsachlop`
--
ALTER TABLE `danhsachlop`
  MODIFY `MaDanhSachLop` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `hocky`
--
ALTER TABLE `hocky`
  MODIFY `MaHocKy` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `hocsinh`
--
ALTER TABLE `hocsinh`
  MODIFY `MaHocSinh` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `khoi`
--
ALTER TABLE `khoi`
  MODIFY `MaKhoi` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `loaikiemtra`
--
ALTER TABLE `loaikiemtra`
  MODIFY `MaLoaiKiemTra` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `lop`
--
ALTER TABLE `lop`
  MODIFY `MaLop` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `monhoc`
--
ALTER TABLE `monhoc`
  MODIFY `MaMonHoc` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `namhoc`
--
ALTER TABLE `namhoc`
  MODIFY `MaNamHoc` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `nhomnguoidung`
--
ALTER TABLE `nhomnguoidung`
  MODIFY `MaNhom` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `quatrinhhoc`
--
ALTER TABLE `quatrinhhoc`
  MODIFY `MaQuaTrinhHoc` int(11) NOT NULL AUTO_INCREMENT;

--
-- Constraints for dumped tables
--

--
-- Constraints for table `bctk_hocky`
--
ALTER TABLE `bctk_hocky`
  ADD CONSTRAINT `fk_bctkhocky_hocky` FOREIGN KEY (`MaHocKy`) REFERENCES `hocky` (`MaHocKy`),
  ADD CONSTRAINT `fk_bctkhocky_namhoc` FOREIGN KEY (`MaNamHoc`) REFERENCES `namhoc` (`MaNamHoc`);

--
-- Constraints for table `bctk_monhoc`
--
ALTER TABLE `bctk_monhoc`
  ADD CONSTRAINT `fk_bctkmonhoc_hocky` FOREIGN KEY (`MaHocKy`) REFERENCES `hocky` (`MaHocKy`),
  ADD CONSTRAINT `fk_bctkmonhoc_monhoc` FOREIGN KEY (`MaMonHoc`) REFERENCES `monhoc` (`MaMonHoc`),
  ADD CONSTRAINT `fk_bctkmonhoc_namhoc` FOREIGN KEY (`MaNamHoc`) REFERENCES `namhoc` (`MaNamHoc`);

--
-- Constraints for table `bdchitietmonhoc`
--
ALTER TABLE `bdchitietmonhoc`
  ADD CONSTRAINT `fk_bdctmonhoc_loaikiemtra` FOREIGN KEY (`MaLoaiKiemTra`) REFERENCES `loaikiemtra` (`MaLoaiKiemTra`);

--
-- Constraints for table `bdmonhoc`
--
ALTER TABLE `bdmonhoc`
  ADD CONSTRAINT `fk_bdmh_monhoc` FOREIGN KEY (`MaMonHoc`) REFERENCES `monhoc` (`MaMonHoc`),
  ADD CONSTRAINT `fk_bdmh_qth` FOREIGN KEY (`MaQuaTrinhHoc`) REFERENCES `quatrinhhoc` (`MaQuaTrinhHoc`);

--
-- Constraints for table `ctbctk_mon`
--
ALTER TABLE `ctbctk_mon`
  ADD CONSTRAINT `fk_ctbctkmon_bctkmh` FOREIGN KEY (`MaBCTKMonHoc`) REFERENCES `bctk_monhoc` (`MaBCTKMonHoc`),
  ADD CONSTRAINT `fk_ctbctkmon_dslop` FOREIGN KEY (`MaDanhSachLop`) REFERENCES `danhsachlop` (`MaDanhSachLop`);

--
-- Constraints for table `ct_dsl`
--
ALTER TABLE `ct_dsl`
  ADD CONSTRAINT `fk_ctdsl_dsl` FOREIGN KEY (`MaDanhSachLop`) REFERENCES `danhsachlop` (`MaDanhSachLop`),
  ADD CONSTRAINT `fk_ctdsl_hs` FOREIGN KEY (`MaHocSinh`) REFERENCES `hocsinh` (`MaHocSinh`);

--
-- Constraints for table `danhsachlop`
--
ALTER TABLE `danhsachlop`
  ADD CONSTRAINT `fk_dslop_lop` FOREIGN KEY (`MaLop`) REFERENCES `lop` (`MaLop`),
  ADD CONSTRAINT `fk_dslop_namhoc` FOREIGN KEY (`MaNamHoc`) REFERENCES `namhoc` (`MaNamHoc`);

--
-- Constraints for table `lop`
--
ALTER TABLE `lop`
  ADD CONSTRAINT `fk_lop_khoi` FOREIGN KEY (`MaKhoi`) REFERENCES `khoi` (`MaKhoi`);

--
-- Constraints for table `nguoidung`
--
ALTER TABLE `nguoidung`
  ADD CONSTRAINT `fk_nd_nhom` FOREIGN KEY (`MaNhom`) REFERENCES `nhomnguoidung` (`MaNhom`);

--
-- Constraints for table `phanquyen`
--
ALTER TABLE `phanquyen`
  ADD CONSTRAINT `fk_pq_chucnang` FOREIGN KEY (`MaChucNang`) REFERENCES `chucnang` (`MaChucNang`),
  ADD CONSTRAINT `fk_pq_nhom` FOREIGN KEY (`MaNhom`) REFERENCES `nhomnguoidung` (`MaNhom`);

--
-- Constraints for table `quatrinhhoc`
--
ALTER TABLE `quatrinhhoc`
  ADD CONSTRAINT `fk_qth_ctdsl` FOREIGN KEY (`MaCT_DSL`) REFERENCES `ct_dsl` (`MaCT_DSL`),
  ADD CONSTRAINT `fk_qth_hocky` FOREIGN KEY (`MaHocKy`) REFERENCES `hocky` (`MaHocKy`);
COMMIT;

/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
