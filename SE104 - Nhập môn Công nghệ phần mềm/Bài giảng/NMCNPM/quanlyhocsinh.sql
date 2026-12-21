-- phpMyAdmin SQL Dump
-- version 5.2.1
-- https://www.phpmyadmin.net/
--
-- Host: 127.0.0.1
-- Generation Time: Mar 30, 2025 at 05:17 PM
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
-- Table structure for table `bangdiemmh`
--

CREATE TABLE `bangdiemmh` (
  `MaBangDiemMH` int(11) NOT NULL,
  `MaMH` int(11) DEFAULT NULL,
  `MaQTH` int(11) DEFAULT NULL,
  `DiemTBMH` decimal(5,2) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `ct_bdmh`
--

CREATE TABLE `ct_bdmh` (
  `MaCTBDMH` int(11) NOT NULL,
  `MaLoaiKiemTra` int(11) DEFAULT NULL,
  `DiemKiemTra` decimal(5,2) DEFAULT NULL,
  `MaBangDiemMH` int(11) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `giaovien`
--

CREATE TABLE `giaovien` (
  `MaGiaoVien` int(11) NOT NULL,
  `TenTaiKhoan` varchar(100) DEFAULT NULL,
  `SoDienThoai` varchar(15) DEFAULT NULL,
  `DiaChi` varchar(255) DEFAULT NULL,
  `Email` varchar(100) DEFAULT NULL,
  `MaTaiKhoan` int(11) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `hocky`
--

CREATE TABLE `hocky` (
  `MaHocKy` int(11) NOT NULL,
  `TenHocKy` varchar(255) DEFAULT NULL,
  `MaNamHoc` int(11) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `hocsinh`
--

CREATE TABLE `hocsinh` (
  `MaHS` int(11) NOT NULL,
  `HoTen` varchar(255) DEFAULT NULL,
  `DiaChi` varchar(255) DEFAULT NULL,
  `SoDienThoai` varchar(15) DEFAULT NULL,
  `Email` varchar(100) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `khoi`
--

CREATE TABLE `khoi` (
  `MaKhoi` int(11) NOT NULL,
  `TenKhoi` varchar(255) DEFAULT NULL,
  `MaNam` int(11) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `loaikiemtra`
--

CREATE TABLE `loaikiemtra` (
  `MaLoaiKiemTra` int(11) NOT NULL,
  `TenLoaiKiemTra` varchar(255) DEFAULT NULL,
  `HeSo` decimal(5,2) DEFAULT NULL,
  `ThoiGianKT` int(11) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `lop`
--

CREATE TABLE `lop` (
  `MaLop` int(11) NOT NULL,
  `TenLop` varchar(255) DEFAULT NULL,
  `MaKhoi` int(11) DEFAULT NULL,
  `SiSo` int(11) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `moiquanhe`
--

CREATE TABLE `moiquanhe` (
  `MaPHHS` int(11) NOT NULL,
  `MaHS` int(11) NOT NULL,
  `TenQuanHe` varchar(255) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `monhoc`
--

CREATE TABLE `monhoc` (
  `MaMH` int(11) NOT NULL,
  `TenMonHoc` varchar(255) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `namhoc`
--

CREATE TABLE `namhoc` (
  `MaNam` int(11) NOT NULL,
  `NamHoc` varchar(255) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `pcgiangday`
--

CREATE TABLE `pcgiangday` (
  `MaGiaoVien` int(11) NOT NULL,
  `MaMH` int(11) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `phuhuynhhs`
--

CREATE TABLE `phuhuynhhs` (
  `MaPHHS` int(11) NOT NULL,
  `TenPHHS` varchar(255) DEFAULT NULL,
  `SoDienThoai` varchar(15) DEFAULT NULL,
  `DiaChi` varchar(255) DEFAULT NULL,
  `Email` varchar(100) DEFAULT NULL,
  `MaHS` int(11) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `quatrinhhoc`
--

CREATE TABLE `quatrinhhoc` (
  `MaQTH` int(11) NOT NULL,
  `MaHS` int(11) DEFAULT NULL,
  `MaLop` int(11) DEFAULT NULL,
  `MaHocKy` int(11) DEFAULT NULL,
  `DiemTBHocKy` decimal(5,2) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `taikhoan`
--

CREATE TABLE `taikhoan` (
  `MaTaiKhoan` int(11) NOT NULL,
  `TenTaiKhoan` varchar(100) DEFAULT NULL,
  `SoDienThoai` varchar(15) DEFAULT NULL,
  `DiaChi` varchar(255) DEFAULT NULL,
  `Email` varchar(100) DEFAULT NULL,
  `IsNull` tinyint(1) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `thamso`
--

CREATE TABLE `thamso` (
  `TuoiToiThieu` int(11) DEFAULT NULL,
  `TuoiToiDa` int(11) DEFAULT NULL,
  `DiemCuaMon` decimal(5,2) DEFAULT NULL,
  `SiSoToiDa` int(11) DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Indexes for dumped tables
--

--
-- Indexes for table `bangdiemmh`
--
ALTER TABLE `bangdiemmh`
  ADD PRIMARY KEY (`MaBangDiemMH`),
  ADD KEY `fk_mh_bdmh` (`MaMH`),
  ADD KEY `fk_bdmn_qtrhoc` (`MaQTH`);

--
-- Indexes for table `ct_bdmh`
--
ALTER TABLE `ct_bdmh`
  ADD PRIMARY KEY (`MaCTBDMH`),
  ADD KEY `fk_ctbdmh_bdmh` (`MaBangDiemMH`),
  ADD KEY `fk_ctbdmn_loaikt` (`MaLoaiKiemTra`);

--
-- Indexes for table `giaovien`
--
ALTER TABLE `giaovien`
  ADD PRIMARY KEY (`MaGiaoVien`),
  ADD KEY `fk_MaTaiKhoan` (`MaTaiKhoan`);

--
-- Indexes for table `hocky`
--
ALTER TABLE `hocky`
  ADD PRIMARY KEY (`MaHocKy`),
  ADD KEY `fk_hk_namhoc` (`MaNamHoc`);

--
-- Indexes for table `hocsinh`
--
ALTER TABLE `hocsinh`
  ADD PRIMARY KEY (`MaHS`);

--
-- Indexes for table `khoi`
--
ALTER TABLE `khoi`
  ADD PRIMARY KEY (`MaKhoi`),
  ADD KEY `fk_khoi_namhoc` (`MaNam`);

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
-- Indexes for table `moiquanhe`
--
ALTER TABLE `moiquanhe`
  ADD PRIMARY KEY (`MaPHHS`,`MaHS`),
  ADD KEY `fk_mqh_hocsinh` (`MaHS`);

--
-- Indexes for table `monhoc`
--
ALTER TABLE `monhoc`
  ADD PRIMARY KEY (`MaMH`);

--
-- Indexes for table `namhoc`
--
ALTER TABLE `namhoc`
  ADD PRIMARY KEY (`MaNam`);

--
-- Indexes for table `pcgiangday`
--
ALTER TABLE `pcgiangday`
  ADD PRIMARY KEY (`MaGiaoVien`,`MaMH`),
  ADD KEY `fk_MaMH` (`MaMH`);

--
-- Indexes for table `phuhuynhhs`
--
ALTER TABLE `phuhuynhhs`
  ADD PRIMARY KEY (`MaPHHS`);

--
-- Indexes for table `quatrinhhoc`
--
ALTER TABLE `quatrinhhoc`
  ADD PRIMARY KEY (`MaQTH`),
  ADD KEY `fk_qth_hocsinh` (`MaHS`),
  ADD KEY `fk_qth_lop` (`MaLop`),
  ADD KEY `fk_qth_hocky` (`MaHocKy`);

--
-- Indexes for table `taikhoan`
--
ALTER TABLE `taikhoan`
  ADD PRIMARY KEY (`MaTaiKhoan`);

--
-- AUTO_INCREMENT for dumped tables
--

--
-- AUTO_INCREMENT for table `bangdiemmh`
--
ALTER TABLE `bangdiemmh`
  MODIFY `MaBangDiemMH` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `hocky`
--
ALTER TABLE `hocky`
  MODIFY `MaHocKy` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `khoi`
--
ALTER TABLE `khoi`
  MODIFY `MaKhoi` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `lop`
--
ALTER TABLE `lop`
  MODIFY `MaLop` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `moiquanhe`
--
ALTER TABLE `moiquanhe`
  MODIFY `MaPHHS` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `namhoc`
--
ALTER TABLE `namhoc`
  MODIFY `MaNam` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `phuhuynhhs`
--
ALTER TABLE `phuhuynhhs`
  MODIFY `MaPHHS` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `taikhoan`
--
ALTER TABLE `taikhoan`
  MODIFY `MaTaiKhoan` int(11) NOT NULL AUTO_INCREMENT;

--
-- Constraints for dumped tables
--

--
-- Constraints for table `bangdiemmh`
--
ALTER TABLE `bangdiemmh`
  ADD CONSTRAINT `fk_bdmn_qtrhoc` FOREIGN KEY (`MaQTH`) REFERENCES `quatrinhhoc` (`MaQTH`),
  ADD CONSTRAINT `fk_mh_bdmh` FOREIGN KEY (`MaMH`) REFERENCES `monhoc` (`MaMH`);

--
-- Constraints for table `ct_bdmh`
--
ALTER TABLE `ct_bdmh`
  ADD CONSTRAINT `ct_bdmh_ibfk_1` FOREIGN KEY (`MaLoaiKiemTra`) REFERENCES `loaikiemtra` (`MaLoaiKiemTra`),
  ADD CONSTRAINT `ct_bdmh_ibfk_2` FOREIGN KEY (`MaBangDiemMH`) REFERENCES `bangdiemmh` (`MaBangDiemMH`),
  ADD CONSTRAINT `fk_ctbdmh_bdmh` FOREIGN KEY (`MaBangDiemMH`) REFERENCES `bangdiemmh` (`MaBangDiemMH`),
  ADD CONSTRAINT `fk_ctbdmn_loaikt` FOREIGN KEY (`MaLoaiKiemTra`) REFERENCES `loaikiemtra` (`MaLoaiKiemTra`);

--
-- Constraints for table `giaovien`
--
ALTER TABLE `giaovien`
  ADD CONSTRAINT `fk_MaTaiKhoan` FOREIGN KEY (`MaTaiKhoan`) REFERENCES `taikhoan` (`MaTaiKhoan`),
  ADD CONSTRAINT `giaovien_ibfk_1` FOREIGN KEY (`MaTaiKhoan`) REFERENCES `taikhoan` (`MaTaiKhoan`);

--
-- Constraints for table `hocky`
--
ALTER TABLE `hocky`
  ADD CONSTRAINT `fk_hk_namhoc` FOREIGN KEY (`MaNamHoc`) REFERENCES `namhoc` (`MaNam`);

--
-- Constraints for table `khoi`
--
ALTER TABLE `khoi`
  ADD CONSTRAINT `fk_khoi_namhoc` FOREIGN KEY (`MaNam`) REFERENCES `namhoc` (`MaNam`);

--
-- Constraints for table `lop`
--
ALTER TABLE `lop`
  ADD CONSTRAINT `fk_lop_khoi` FOREIGN KEY (`MaKhoi`) REFERENCES `khoi` (`MaKhoi`);

--
-- Constraints for table `moiquanhe`
--
ALTER TABLE `moiquanhe`
  ADD CONSTRAINT `fk_mqh_hocsinh` FOREIGN KEY (`MaHS`) REFERENCES `hocsinh` (`MaHS`),
  ADD CONSTRAINT `fk_mqh_phhs` FOREIGN KEY (`MaPHHS`) REFERENCES `phuhuynhhs` (`MaPHHS`);

--
-- Constraints for table `pcgiangday`
--
ALTER TABLE `pcgiangday`
  ADD CONSTRAINT `fk_MaGiaoVien` FOREIGN KEY (`MaGiaoVien`) REFERENCES `giaovien` (`MaGiaoVien`),
  ADD CONSTRAINT `fk_MaMH` FOREIGN KEY (`MaMH`) REFERENCES `monhoc` (`MaMH`),
  ADD CONSTRAINT `pcgiangday_ibfk_1` FOREIGN KEY (`MaGiaoVien`) REFERENCES `giaovien` (`MaGiaoVien`),
  ADD CONSTRAINT `pcgiangday_ibfk_2` FOREIGN KEY (`MaMH`) REFERENCES `monhoc` (`MaMH`);

--
-- Constraints for table `quatrinhhoc`
--
ALTER TABLE `quatrinhhoc`
  ADD CONSTRAINT `fk_qth_hocky` FOREIGN KEY (`MaHocKy`) REFERENCES `hocky` (`MaHocKy`),
  ADD CONSTRAINT `fk_qth_hocsinh` FOREIGN KEY (`MaHS`) REFERENCES `hocsinh` (`MaHS`),
  ADD CONSTRAINT `fk_qth_lop` FOREIGN KEY (`MaLop`) REFERENCES `lop` (`MaLop`);
COMMIT;

/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
