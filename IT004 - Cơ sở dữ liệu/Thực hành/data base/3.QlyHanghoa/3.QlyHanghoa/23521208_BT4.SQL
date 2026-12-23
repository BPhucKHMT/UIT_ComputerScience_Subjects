Create database PartShipmentDB
go
use PartShipmentDB
go
Create table Nhacungcap 
(
maNCC		varchar(5),
tenNCC	varchar(20), 
trangthai 	numeric(2),
thanhpho	varchar(30),
Constraint PKNcc primary key (maNCC)
)


create table Phutung 
(
 maPT		varchar(5),
 tenPT	varchar(10),
 mausac	varchar(10),
 khoiluong	float,
 thanhpho	 varchar(30),
 Constraint PKPt Primary Key (maPT) 
)


Create table Vanchuyen 
(
maNCC		varchar(5) ,
maPT		varchar(5),
soluong	numeric(5), 
Constraint PKVc primary key (maNCC,maPT),
Constraint FKShip1 foreign key (maNCC) references Nhacungcap (maNCC),
Constraint FKShip2 foreign key (maPT) references Phutung (maPT)
)


insert into Nhacungcap values ('S1','Smith','20','London')
insert into Nhacungcap values ('S2','Jones','10','Paris')
insert into Nhacungcap values ('S3','Blake','30','Paris')
insert into Nhacungcap values ('S4','Clark','20','London')
insert into Nhacungcap values ('S5','Adams','30','Athens')


Insert  into Phutung values  ( 'P1' , 'Nut' , 'Red' , 12.0 , 'London')
Insert  into Phutung values  ( 'P2' , 'Bolt' , 'Green', 17.0 , 'Paris')
Insert  into Phutung values  ( 'P3' , 'Screw' , 'Blue', 17.0 , 'Oslo')
Insert  into Phutung values  ( 'P4' , 'Screw' , 'Red' , 14.0 , 'London')
Insert  into Phutung values  ( 'P5' , 'Cam' , 'Blue' , 12.0 , 'Paris')
Insert  into Phutung values  ( 'P6' , 'Cog' , 'Red' , 19.0 , 'London')



Insert into Vanchuyen values ('S1','P1',300)
Insert into Vanchuyen values ('S1','P2',200)
Insert into Vanchuyen values ('S1','P3',400)
Insert into Vanchuyen values ('S1','P4',200)
Insert into Vanchuyen values ('S1','P5',100)
Insert into Vanchuyen values ('S1','P6',100)
Insert into Vanchuyen values ('S2','P1',300)
Insert into Vanchuyen values ('S2','P2',400)
Insert into Vanchuyen values ('S3','P2',200)
Insert into Vanchuyen values ('S4','P2',200)
Insert into Vanchuyen values ('S4','P4',300)
Insert into Vanchuyen values ('S4','P5',400)

select * from Vanchuyen 

---Câu 1: Hiển thị thông tin (maNCC, tenNCC, thanhpho) của tất cả nhà cung cấp.
SELECT maNCC , tenNCC , thanhpho
FROM Nhacungcap

---Câu 2: Hiển thị thông tin của tất cả các phụ tùng.
SELECT *
FROM Phutung

---Câu 3:Hiển thị thông tin các nhà cung cấp ở thành phố London.
SELECT *
FROM Nhacungcap
WHERE thanhpho='London'

---Câu 4:Hiển thị mã phụ tùng, tên và màu sắc của tất cả các phụ tùng ở thành phố Paris.  
SELECT  maPT, tenPT, mausac
FROM Phutung
where thanhpho = 'Paris'

---Câu 5: Hiển thị mã phụ tùng, tên, khối lượng của những phụ tùng có khối lượng lớn hơn 15
SELECT maPT , tenPT , khoiluong
FROM Phutung
WHERE khoiluong >15

---Câu 6:Tìm những phụ tùng (maPT, tenPt, mausac) có khối lượng lớn hơn 15, không phải màu đỏ (red). 
SELECT maPT, tenPt , mausac
FROM Phutung
where mausac <> 'red' and khoiluong>15

---Câu 7: Tìm những phụ tùng (maPT, tenPt, mausac) có khối lượng lớn hơn 15, màu sắc khác màu đỏ (red) và xanh (green).
SELECT maPT, tenPT, mausac
FROM Phutung
WHERE khoiluong > 15 AND mausac NOT IN ('red', 'green');

---Câu 8: Hiển thị những phụ tùng (maPT, tenPT, khối lượng) có khối lượng lớn hơn 15 và nhỏ hơn 20, sắp xếp theo tên phụ tùng.
SELECT maPT, tenPT  ,  khoiluong
FROM Phutung
WHERE khoiluong BETWEEN 16 AND 19 
ORDER BY tenPT 

---Câu 9: Hiển thị những phụ tùng được vận chuyển bởi nhà cung cấp có mã số S1. Không hiển thị kết quả trùng. (sử dụng phép kết).
SELECT DISTINCT P.maPT, P.tenPT, P.mausac, P.khoiluong
FROM Vanchuyen V
JOIN Phutung P ON V.maPT = P.maPT
WHERE V.maNCC = 'S1';

---Câu 10: Hiển thị những nhà cung cấp vận chuyển phụ tùng có mã là P1 (sử dụng phép kết). 
SELECT DISTINCT N.maNCC, N.tenNCC, N.trangthai, N.thanhpho
FROM Nhacungcap N
JOIN Vanchuyen V ON N.maNCC = V.maNCC
WHERE V.maPT = 'P1';

---Câu 11: Hiển thị thông tin nhà cung cấp ở thành phố London và có vận chuyển phụ tùng của thành phố London.
--Không hiển thị kết quả trùng. (Sử dụng phép kết)
SELECT DISTINCT N.maNCC, N.tenNCC, N.trangthai, N.thanhpho
FROM Nhacungcap N
JOIN Vanchuyen V on V.maNCC = N.maNCC 
JOIN PhuTung P on  P.maPT = V.maPT
WHERE N.thanhpho = 'London' AND P.thanhpho='London'

---Câu 12: Lặp lại câu 9 nhưng sử dụng toán tử IN. 
SELECT DISTINCT P.maPT, P.tenPT, P.mausac, P.khoiluong
FROM Phutung P
WHERE P.maPT IN (SELECT maPT from Vanchuyen WHERE MaNCC = 'S1')

---Câu 13: Lặp lại câu 10 nhưng sử dụng toán tử IN 
SELECT DISTINCT N.maNCC, N.tenNCC, N.trangthai, N.thanhpho
FROM Nhacungcap N
WHERE N.maNCC IN (SELECT maNCC FROM Vanchuyen where maPT= 'P1')

---Câu 14: Lặp lại câu 9 nhưng sử dụng toán tử EXISTS
SELECT DISTINCT P.maPT, P.tenPT, P.mausac, P.khoiluong
FROM Phutung P
WHERE EXISTS (
SELECT *
FROM Vanchuyen V
WHERE V.MaNCC = 'S1' AND P.maPT = V.maPT
)

---Câu 15:Lặp lại câu 10 nhưng sử dụng toán tử EXISTS
SELECT DISTINCT N.maNCC, N.tenNCC, N.trangthai, N.thanhpho
FROM Nhacungcap N
WHERE EXISTS(
SELECT *
FROM Vanchuyen V
WHERE maPT = 'P1' AND N.maNCC = V.maNCC
)

---Câu 16: Lặp lại câu 11 nhưng sử dụng truy vấn con. Sử dụng toán tử IN. 
SELECT DISTINCT N.maNCC, N.tenNCC, N.trangthai, N.thanhpho
FROM Nhacungcap N
WHERE N.thanhpho = 'London' AND N.maNCC IN (
    SELECT V.maNCC
    FROM Vanchuyen V
    WHERE V.maPT IN (
      SELECT P.maPT
      FROM Phutung P
      WHERE P.thanhpho = 'London'
    )
  )

---Câu 17: Lặp lại câu 11 nhưng dùng truy vấn con. Sử dụng toán tử EXISTS. 
SELECT DISTINCT N.maNCC, N.tenNCC, N.trangthai, N.thanhpho
FROM Nhacungcap N
WHERE N.thanhpho = 'London' AND EXISTS (
	SELECT *
	FROM VanChuyen V
	WHERE EXISTS ( 
		SELECT *
		FROM PhuTung P 
		WHERE P.thanhpho ='London' AND V.maPT = P.maPT
	) AND V.maNCC = N.maNCC
)

---Câu 18:Tìm nhà cung cấp chưa vận chuyển bất kỳ phụ tùng nào. Sử dụng NOT IN.
SELECT *
FROM Nhacungcap N
WHERE N.maNCC NOT IN (SELECT maNCC FROM Vanchuyen)

---Câu 19: Tìm nhà cung cấp chưa vận chuyển bất kỳ phụ tùng nào. Sử dụng NOT EXISTS. 
SELECT *
FROM NHACUNGCAP N
WHERE NOT EXISTS (
	SELECT *
	FROM Vanchuyen V
	WHERE V.maNCC = N.maNCC
)

---Câu 20: Tìm nhà cung cấp chưa vận chuyển bất kỳ phụ tùng nào. Sử dụng outer JOIN (Phép kết ngoài)
SELECT DISTINCT N.maNCC , tenNCC , trangthai,thanhpho
FROM Nhacungcap N
LEFT JOIN  Vanchuyen V ON N.maNCC = V.maNCC
WHERE V.maNCC IS NULL

---Câu 21:Có tất cả bao nhiêu nhà cung cấp?  
SELECT COUNT(*) AS SOLUONGNCC
FROM Nhacungcap

---Câu 22: Có tất cả bao nhiêu nhà cung cấp ở London? 
SELECT COUNT(*) AS SOLUONGNCC
FROM Nhacungcap
WHERE thanhpho = 'London'

---Câu 23: Hiển thị trị giá cao nhất, thấp nhất của trangthai của các nhà cung cấp.
SELECT MAX(trangthai) as MAX_TrangThai , MIN(trangthai) as MIN_TrangThai
FROM Nhacungcap

---Câu 24: Hiển thị giá trị cao nhất, thấp nhất của trangthai trong table nhacungcap ở thành phố London.
	SELECT MAX(trangthai) as MAX_TrangThai , MIN(trangthai) as MIN_TrangThai
	FROM Nhacungcap
	WHERE thanhpho='London'

---Câu 25: Mỗi nhà cung cấp vận chuyển bao nhiêu phụ tùng? Chỉ hiển thị mã nhà cung cấp, tổng số phụ tùng đã vận chuyển.
SELECT maNCC , SUM(soluong) AS SOPHUTUNG
FROM Vanchuyen
GROUP BY maNCC

---Câu 26:  Mỗi nhà cung cấp vận chuyển bao nhiêu phụ tùng? Hiển thị mã nhà cung 
---cấp, tên, thành phố của nhà cung cấp và tổng số phụ tùng đã vận chuyển
SELECT N.maNCC, N.tenNCC, N.thanhpho, SUM(soluong) AS SOPHUTUNG
FROM Nhacungcap N
LEFT JOIN Vanchuyen V ON N.maNCC = V.maNCC
GROUP BY N.maNCC, N.tenNCC, N.thanhpho;

---Câu 27:Nhà cung cấp nào đã vận chuyển tổng cộng nhiều hơn 500 phụ tùng? Chỉ hiển thị mã nhà cung cấp
SELECT maNCC  --, SUM(soluong) AS SOPHUTUNG
FROM Vanchuyen
GROUP BY maNCC
HAVING SUM(soluong) > 500

---Câu 28:Nhà cung cấp nào đã vận chuyển nhiều hơn 300 phụ tùng màu đỏ (red). Chỉ hiển thị mã nhà cung cấp.
SELECT maNCC --, SUM(soluong) as SOPHUTUNG
FROM Vanchuyen V
JOIN PhuTung P on P.maPT = V.maPT
WHERE mausac = 'red'
GROUP BY maNCC
HAVING SUM(soluong) >300

---Câu 29:Nhà cung cấp nào đã vận chuyển nhiều hơn 300 phụ tùng màu đỏ (red). 
--Hiển thị mã nhà cung cấp, tên, thành phố và số lượng phụ tùng màu đỏ đã 
--vận chuyển. 
SELECT N.maNCC, N.tenNCC, N.thanhpho, SUM(soluong) AS SoLuongPhuTungDo
FROM Nhacungcap N
JOIN Vanchuyen V ON N.maNCC = V.maNCC
JOIN Phutung P ON V.maPT = P.maPT
WHERE P.mausac = 'red'
GROUP BY N.maNCC, N.tenNCC, N.thanhpho
HAVING SUM(soluong) > 300;

---Câu 30:Có bao nhiêu nhà cung cấp ở mỗi thành phố. 
SELECT thanhpho, COUNT(*) AS SoLuongNhaCungCap
FROM Nhacungcap
GROUP BY thanhpho;

---Câu 31:. Nhà cung cấp nào đã vận chuyển nhiều phụ tùng nhất. Hiển thị tên nhà 
--cung cấp và số lượng phụ tùng đã vận chuyển.
SELECT TOP 1 WITH TIES N.tenNCC, SUM(soluong) AS SoLuongPhuTung
FROM Nhacungcap N
JOIN Vanchuyen V ON N.maNCC = V.maNCC
GROUP BY N.maNCC, N.tenNCC
ORDER BY SUM(soluong) DESC

---Câu 32: Thành phố nào có cả nhà cung cấp và phụ tùng.
SELECT DISTINCT N.thanhpho
FROM Nhacungcap N
JOIN Phutung P ON N.thanhpho = P.thanhpho;

---Câu 33: Viết câu lệnh SQL để insert nhà cung cấp mới: S6, Duncan, 30, Paris.
INSERT INTO Nhacungcap VALUES ('S6','Duncan','30','Paris')

---Câu 34: Viết câu lệnh SQL để thay đổi thanh phố S6 (ở câu 33) thành Sydney. 
UPDATE Nhacungcap
SET thanhpho = 'Sydney'
WHERE maNCC = 'S6';

---Câu 35: Viết câu lệnh SQL tăng trangthai của nhà cung cấp ở London lên thêm 10.
UPDATE Nhacungcap
SET trangthai = trangthai + 10
WHERE thanhpho = 'London';

---Câu 36:Viết câu lệnh SQL xoá nhà cung cấp S6
DELETE FROM Nhacungcap
WHERE maNCC = 'S6';
