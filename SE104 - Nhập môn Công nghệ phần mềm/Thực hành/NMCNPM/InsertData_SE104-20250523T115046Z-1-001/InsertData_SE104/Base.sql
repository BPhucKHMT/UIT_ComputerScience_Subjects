INSERT INTO `hocky` (`MaHocKy`, `TenHocKy`) VALUES
(1, 'Học kỳ 1'),
(2, 'Học kỳ 2');

--
-- Dumping data for table `khoi`
--

INSERT INTO `khoi` (`MaKhoi`, `TenKhoi`) VALUES
(1, 'Khối 10'),
(2, 'Khối 11'),
(3, 'Khối 12');

--
-- Dumping data for table `loaikiemtra`
--

INSERT INTO `loaikiemtra` (`MaLoaiKiemTra`, `TenLoaiKiemTra`, `HeSo`) VALUES
(1, 'Kiểm tra miệng', 1),
(2, 'Kiểm tra 15 phút', 1),
(3, 'Kiểm tra giữa kỳ', 2),
(4, 'Kiểm tra cuối kỳ', 3);

--
-- Dumping data for table `lop`
--

INSERT INTO `lop` (`MaLop`, `TenLop`, `MaKhoi`) VALUES
(1, '10A', 1),
(2, '10B', 1),
(3, '10C', 1),
(4, '11A', 2),
(5, '11B', 2),
(6, '11C', 2),
(7, '12A', 3),
(8, '12B', 3),
(9, '12C', 3);

--
-- Dumping data for table `monhoc`
--

INSERT INTO `monhoc` (`MaMonHoc`, `TenMonHoc`, `HeSo`) VALUES
(1, 'Toán', 2),
(2, 'Ngữ văn', 2),
(3, 'Vật lý', 1),
(4, 'Hóa học', 1),
(5, 'Sinh học', 1),
(6, 'Lịch sử', 1),
(7, 'Địa lý', 1),
(8, 'GDCD', 1),
(9, 'Tiếng Anh', 2),
(10, 'Tin học', 1),
(11, 'Công nghệ', 1),
(12, 'GDQP-AN', 1);

--
-- Dumping data for table `namhoc`
--

INSERT INTO `namhoc` (`MaNamHoc`, `TenNamHoc`, `Nam1`, `Nam2`) VALUES
(1, '2015-2016', '2015', '2016'),
(2, '2016-2017', '2016', '2017'),
(3, '2017-2018', '2017', '2018'),
(4, '2018-2019', '2018', '2019');
