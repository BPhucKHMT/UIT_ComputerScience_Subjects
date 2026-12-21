-- Chay lenh tao CSDL truoc
CREATE DATABASE QUANLIGIAOVU_0208
GO
-- Refesh lai CSDL moi lam tiep cac lenh sau
USE QUANLIGIAOVU_0208
GO
-------------------------------------------------
-------------------------------------------------
-- Tao bang + khoa chinh,khoa ngoai
CREATE TABLE KHOA(
	MAKHOA	char(4),
	TENKHOA	varchar(40),
	NGTLAP	smalldatetime,
	TRGKHOA	char(4)
	CONSTRAINT PK_KHOA PRIMARY KEY(MAKHOA)
)

CREATE TABLE MONHOC(
	MAMH	char(10),
	TENMH	varchar(40),
	TCLT	tinyint,
	TCTH	tinyint,
	MAKHOA	char(4),
	CONSTRAINT PK_MH PRIMARY KEY(MAMH)
)

CREATE TABLE DIEUKIEN(
	MAMH		char(10),
	MAMH_TRUOC	char(10),
	CONSTRAINT PK_DK PRIMARY KEY(MAMH,MAMH_TRUOC)
)

CREATE TABLE GIAOVIEN(
	MAGV		char(4),
	HOTEN		varchar(40),
	HOCVI		varchar(10),
	HOCHAM		varchar(10),
	GIOITINH	varchar(3),
	NGSINH		smalldatetime,
	NGVL		smalldatetime,
	HESO		numeric(4,2),
	MUCLUONG	money,
	MAKHOA		char(4),
	CONSTRAINT PK_GV PRIMARY KEY(MAGV)
)

CREATE TABLE LOP(
	MALOP	char(3),
	TENLOP	varchar(40),
	TRGLOP	char(5),
	SISO	tinyint,
	MAGVCN	char(4),
	CONSTRAINT PK_LOP PRIMARY KEY(MALOP)
)

CREATE TABLE HOCVIEN(
	MAHV		char(5),
	HO		varchar(40),
	TEN		varchar(10),
	NGSINH		smalldatetime,
	GIOITINH	varchar(3),
	NOISINH		varchar(40),
	MALOP		char(3),
	CONSTRAINT PK_HV PRIMARY KEY(MAHV)
)


CREATE TABLE GIANGDAY(
	MALOP	char(3),
	MAMH	char(10),
	MAGV	char(4),
	HOCKY	tinyint,
	NAM	smallint,
	TUNGAY	smalldatetime,
	DENNGAY	smalldatetime,
	CONSTRAINT PK_GD PRIMARY KEY(MALOP,MAMH)
)

CREATE TABLE KETQUATHI(
	MAHV	char(5),
	MAMH	char(10),
	LANTHI	tinyint,
	NGTHI	smalldatetime,
	DIEM	numeric(4,2),
	KQUA	varchar(10),
	CONSTRAINT PK_KQ PRIMARY KEY(MAHV,MAMH,LANTHI)
)

-------------------------------------------
-- KHOA 	
ALTER TABLE KHOA ADD CONSTRAINT FK_KHOA FOREIGN KEY(TRGKHOA) REFERENCES GIAOVIEN(MAGV)
-------------------------------------------
-- MONHOC 		
ALTER TABLE MONHOC ADD CONSTRAINT FK_MH FOREIGN KEY(MAKHOA) REFERENCES KHOA(MAKHOA)
-------------------------------------------
-- DIEUKIEN 	
ALTER TABLE DIEUKIEN ADD CONSTRAINT FK01_DK FOREIGN KEY(MAMH) REFERENCES MONHOC(MAMH)
ALTER TABLE DIEUKIEN ADD CONSTRAINT FK02_DK FOREIGN KEY(MAMH_TRUOC) REFERENCES MONHOC(MAMH)
-------------------------------------------
-- GIAOVIEN
ALTER TABLE GIAOVIEN ADD CONSTRAINT FK_GV FOREIGN KEY(MAKHOA) REFERENCES KHOA(MAKHOA)
-------------------------------------------
-- LOP
ALTER TABLE LOP ADD CONSTRAINT FK01_LOP FOREIGN KEY(TRGLOP) REFERENCES HOCVIEN(MAHV)
ALTER TABLE LOP ADD CONSTRAINT FK02_LOP FOREIGN KEY(MAGVCN) REFERENCES GIAOVIEN(MAGV)
-------------------------------------------
-- HOCVIEN
ALTER TABLE HOCVIEN ADD CONSTRAINT FK_HV FOREIGN KEY(MALOP) REFERENCES LOP(MALOP)
-------------------------------------------
-- GIANGDAY
ALTER TABLE GIANGDAY ADD CONSTRAINT FK01_GD FOREIGN KEY(MALOP) REFERENCES LOP(MALOP)
ALTER TABLE GIANGDAY ADD CONSTRAINT FK02_GD FOREIGN KEY(MAMH) REFERENCES MONHOC(MAMH)
ALTER TABLE GIANGDAY ADD CONSTRAINT FK03_GD FOREIGN KEY(MAGV) REFERENCES GIAOVIEN(MAGV)
-------------------------------------------
-- KETQUATHI
ALTER TABLE KETQUATHI ADD CONSTRAINT FK01_KQ FOREIGN KEY(MAHV) REFERENCES HOCVIEN(MAHV)
ALTER TABLE KETQUATHI ADD CONSTRAINT FK02_KQ FOREIGN KEY(MAMH) REFERENCES MONHOC(MAMH)

-------------------------------------------------
-------------------------------------------------
-- Nhap lieu
ALTER TABLE KHOA NOCHECK CONSTRAINT ALL
ALTER TABLE LOP NOCHECK CONSTRAINT ALL
ALTER TABLE MONHOC NOCHECK CONSTRAINT ALL
ALTER TABLE DIEUKIEN NOCHECK CONSTRAINT ALL
ALTER TABLE GIAOVIEN NOCHECK CONSTRAINT ALL
ALTER TABLE HOCVIEN NOCHECK CONSTRAINT ALL
ALTER TABLE GIANGDAY NOCHECK CONSTRAINT ALL
ALTER TABLE KETQUATHI NOCHECK CONSTRAINT ALL

delete from KHOA
delete from LOP
delete from MONHOC
delete from DIEUKIEN
delete from GIAOVIEN
delete from HOCVIEN
delete from GIANGDAY
delete from KETQUATHI

set dateformat dmy
-- KHOA
INSERT INTO KHOA VALUES('KHMT','Khoa hoc may tinh','06/07/2005','GV01')
INSERT INTO KHOA VALUES('HTTT','He thong thong tin','06/07/2005','GV02')
INSERT INTO KHOA VALUES('CNPM','Cong nghe phan mem','06/07/2005','GV04')
INSERT INTO KHOA VALUES('MTT','Mang va truyen thong','20/10/2005','GV03')
INSERT INTO KHOA VALUES('KTMT','Ky thuat may tinh','20/12/2005','Null')

-- LOP
INSERT INTO LOP VALUES('K11','Lop 1 khoa 1','K1108',11,'GV07')
INSERT INTO LOP VALUES('K12','Lop 2 khoa 1','K1205',12,'GV09')
INSERT INTO LOP VALUES('K13','Lop 3 khoa 1','K1305',12,'GV14')

-- MONHOC
INSERT INTO MONHOC VALUES('THDC','Tin hoc dai cuong',4,1,'KHMT')
INSERT INTO MONHOC VALUES('CTRR','Cau truc roi rac',5,0,'KHMT')
INSERT INTO MONHOC VALUES('CSDL','Co so du lieu',3,1,'HTTT')
INSERT INTO MONHOC VALUES('CTDLGT','Cau truc du lieu va giai thuat',3,1,'KHMT')
INSERT INTO MONHOC VALUES('PTTKTT','Phan tich thiet ke thuat toan',3,0,'KHMT')
INSERT INTO MONHOC VALUES('DHMT','Do hoa may tinh',3,1,'KHMT')
INSERT INTO MONHOC VALUES('KTMT','Kien truc may tinh',3,0,'KTMT')
INSERT INTO MONHOC VALUES('TKCSDL','Thiet ke co so du lieu',3,1,'HTTT')
INSERT INTO MONHOC VALUES('PTTKHTTT','Phan tich thiet ke he thong thong tin',4,1,'HTTT')
INSERT INTO MONHOC VALUES('HDH','He dieu hanh',4,0,'KTMT')
INSERT INTO MONHOC VALUES('NMCNPM','Nhap mon cong nghe phan mem',3,0,'CNPM')
INSERT INTO MONHOC VALUES('LTCFW','Lap trinh C for win',3,1,'CNPM')
INSERT INTO MONHOC VALUES('LTHDT','Lap trinh huong doi tuong',3,1,'CNPM')

-- DIEUKIEN
INSERT INTO DIEUKIEN VALUES('CSDL','CTRR')
INSERT INTO DIEUKIEN VALUES('CSDL','CTDLGT')
INSERT INTO DIEUKIEN VALUES('CTDLGT','THDC')
INSERT INTO DIEUKIEN VALUES('PTTKTT','THDC')
INSERT INTO DIEUKIEN VALUES('PTTKTT','CTDLGT')
INSERT INTO DIEUKIEN VALUES('DHMT','THDC')
INSERT INTO DIEUKIEN VALUES('LTHDT','THDC')
INSERT INTO DIEUKIEN VALUES('PTTKHTTT','CSDL')

-- GIANGDAY
INSERT INTO GIANGDAY VALUES('K11','THDC','GV07',1,2006,'01/02/2006','05/12/2006')
INSERT INTO GIANGDAY VALUES('K12','THDC','GV06',1,2006,'01/02/2006','05/12/2006')
INSERT INTO GIANGDAY VALUES('K13','THDC','GV15',1,2006,'01/02/2006','05/12/2006')
INSERT INTO GIANGDAY VALUES('K11','CTRR','GV02',1,2006,'01/09/2006','17/5/2006')
INSERT INTO GIANGDAY VALUES('K12','CTRR','GV02',1,2006,'01/09/2006','17/5/2006')
INSERT INTO GIANGDAY VALUES('K13','CTRR','GV08',1,2006,'01/09/2006','17/5/2006')
INSERT INTO GIANGDAY VALUES('K11','CSDL','GV05',2,2006,'06/01/2006','15/7/2006')
INSERT INTO GIANGDAY VALUES('K12','CSDL','GV09',2,2006,'06/01/2006','15/7/2006')
INSERT INTO GIANGDAY VALUES('K13','CTDLGT','GV15',2,2006,'06/01/2006','15/7/2006')
INSERT INTO GIANGDAY VALUES('K13','CSDL','GV05',3,2006,'08/01/2006','15/12/2006')
INSERT INTO GIANGDAY VALUES('K13','DHMT','GV07',3,2006,'08/01/2006','15/12/2006')
INSERT INTO GIANGDAY VALUES('K11','CTDLGT','GV15',3,2006,'08/01/2006','15/12/2006')
INSERT INTO GIANGDAY VALUES('K12','CTDLGT','GV15',3,2006,'08/01/2006','15/12/2006')
INSERT INTO GIANGDAY VALUES('K11','HDH','GV04',1,2007,'01/02/2007','18/2/2007')
INSERT INTO GIANGDAY VALUES('K12','HDH','GV04',1,2007,'01/02/2007','20/3/2007')
INSERT INTO GIANGDAY VALUES('K11','DHMT','GV07',1,2007,'18/2/2007','20/3/2007')

-- GIAOVIEN
INSERT INTO GIAOVIEN VALUES('GV01','Ho Thanh Son','PTS','GS','Nam','05/02/1950','01/11/2004',5,2250000,'KHMT')
INSERT INTO GIAOVIEN VALUES('GV02','Tran Tam Thanh','TS','PGS','Nam','17/12/1965','20/4/2004',4.5,2025000,'HTTT')
INSERT INTO GIAOVIEN VALUES('GV03','Do Nghiem Phung','TS','GS','Nu','08/01/1950','23/9/2004',4,1800000,'CNPM')
INSERT INTO GIAOVIEN VALUES('GV04','Tran Nam Son','TS','PGS','Nam','22/2/1961','01/12/2005',4.5,2025000,'KTMT')
INSERT INTO GIAOVIEN VALUES('GV05','Mai Thanh Danh','ThS','GV','Nam','03/12/1958','01/12/2005',3,1350000,'HTTT')
INSERT INTO GIAOVIEN VALUES('GV06','Tran Doan Hung','TS','GV','Nam','03/11/1953','01/12/2005',4.5,2025000,'KHMT')
INSERT INTO GIAOVIEN VALUES('GV07','Nguyen Minh Tien','ThS','GV','Nam','23/11/1971','03/01/2005',4,1800000,'KHMT')
INSERT INTO GIAOVIEN VALUES('GV08','Le Thi Tran','KS','Null','Nu','26/3/1974','03/01/2005',1.69,760500,'KHMT')
INSERT INTO GIAOVIEN VALUES('GV09','Nguyen To Lan','ThS','GV','Nu','31/12/1966','03/01/2005',4,1800000,'HTTT')
INSERT INTO GIAOVIEN VALUES('GV10','Le Tran Anh Loan','KS','Null','Nu','17/7/1972','03/01/2005',1.86,837000,'CNPM')
INSERT INTO GIAOVIEN VALUES('GV11','Ho Thanh Tung','CN','GV','Nam','01/12/1980','15/5/2005',2.67,1201500,'MTT')
INSERT INTO GIAOVIEN VALUES('GV12','Tran Van Anh','CN','Null','Nu','29/3/1981','15/5/2005',1.69,760500,'CNPM')
INSERT INTO GIAOVIEN VALUES('GV13','Nguyen Linh Dan','CN','Null','Nu','23/5/1980','15/5/2005',1.69,760500,'KTMT')
INSERT INTO GIAOVIEN VALUES('GV14','Truong Minh Chau','ThS','GV','Nu','30/11/1976','15/5/2005',3,1350000,'MTT')
INSERT INTO GIAOVIEN VALUES('GV15','Le Ha Thanh','ThS','GV','Nam','05/04/1978','15/5/2005',3,1350000,'KHMT')

-- HOCVIEN
INSERT INTO HOCVIEN VALUES('K1101','Nguyen Van','A','27/1/1986','Nam','TpHCM','K11')
INSERT INTO HOCVIEN VALUES('K1102','Tran Ngoc','Han','14/3/1986','Nu','Kien Giang','K11')
INSERT INTO HOCVIEN VALUES('K1103','Ha Duy','Lap','18/4/1986','Nam','Nghe An','K11')
INSERT INTO HOCVIEN VALUES('K1104','Tran Ngoc','Linh','30/3/1986','Nu','Tay Ninh','K11')
INSERT INTO HOCVIEN VALUES('K1105','Tran Minh','Long','27/2/1986','Nam','TpHCM','K11')
INSERT INTO HOCVIEN VALUES('K1106','Le Nhat','Minh','24/1/1986','Nam','TpHCM','K11')
INSERT INTO HOCVIEN VALUES('K1107','Nguyen Nhu','Nhut','27/1/1986','Nam','Ha Noi','K11')
INSERT INTO HOCVIEN VALUES('K1108','Nguyen Manh','Tam','27/2/1986','Nam','Kien Giang','K11')
INSERT INTO HOCVIEN VALUES('K1109','Phan Thi Thanh','Tam','27/1/1986','Nu','Vinh Long','K11')
INSERT INTO HOCVIEN VALUES('K1110','Le Hoai','Thuong','02/05/1986','Nu','Can Tho','K11')
INSERT INTO HOCVIEN VALUES('K1111','Le Ha','Vinh','25/12/1986','Nam','Vinh Long','K11')
INSERT INTO HOCVIEN VALUES('K1201','Nguyen Van','B','02/11/1986','Nam','TpHCM','K12')
INSERT INTO HOCVIEN VALUES('K1202','Nguyen Thi Kim','Duyen','18/1/1986','Nu','TpHCM','K12')
INSERT INTO HOCVIEN VALUES('K1203','Tran Thi Kim','Duyen','17/9/1986','Nu','TpHCM','K12')
INSERT INTO HOCVIEN VALUES('K1204','Truong My','Hanh','19/5/1986','Nu','Dong Nai','K12')
INSERT INTO HOCVIEN VALUES('K1205','Nguyen Thanh','Nam','17/4/1986','Nam','TpHCM','K12')
INSERT INTO HOCVIEN VALUES('K1206','Nguyen Thi Truc','Thanh','03/04/1986','Nu','Kien Giang','K12')
INSERT INTO HOCVIEN VALUES('K1207','Tran Thi Bich','Thuy','02/08/1986','Nu','Nghe An','K12')
INSERT INTO HOCVIEN VALUES('K1208','Huynh Thi Kim','Trieu','04/08/1986','Nu','Tay Ninh','K12')
INSERT INTO HOCVIEN VALUES('K1209','Pham Thanh','Trieu','23/2/1986','Nam','TpHCM','K12')
INSERT INTO HOCVIEN VALUES('K1210','Ngo Thanh','Tuan','14/2/1986','Nam','TpHCM','K12')
INSERT INTO HOCVIEN VALUES('K1211','Do Thi','Xuan','03/09/1986','Nu','Ha Noi','K12')
INSERT INTO HOCVIEN VALUES('K1212','Le Thi Phi','Yen','03/12/1986','Nu','TpHCM','K12')
INSERT INTO HOCVIEN VALUES('K1301','Nguyen Thi Kim','Cuc','06/09/1986','Nu','Kien Giang','K13')
INSERT INTO HOCVIEN VALUES('K1302','Truong Thi My','Hien','18/3/1986','Nu','Nghe An','K13')
INSERT INTO HOCVIEN VALUES('K1303','Le Duc','Hien','21/3/1986','Nam','Tay Ninh','K13')
INSERT INTO HOCVIEN VALUES('K1304','Le Quang','Hien','18/4/1986','Nam','TpHCM','K13')
INSERT INTO HOCVIEN VALUES('K1305','Le Thi','Huong','27/3/1986','Nu','TpHCM','K13')
INSERT INTO HOCVIEN VALUES('K1306','Nguyen Thai','Huu','30/3/1986','Nam','Ha Noi','K13')
INSERT INTO HOCVIEN VALUES('K1307','Tran Minh','Man','28/5/1986','Nam','TpHCM','K13')
INSERT INTO HOCVIEN VALUES('K1308','Nguyen Hieu','Nghia','04/08/1986','Nam','Kien Giang','K13')
INSERT INTO HOCVIEN VALUES('K1309','Nguyen Trung','Nghia','18/1/1987','Nam','Nghe An','K13')
INSERT INTO HOCVIEN VALUES('K1310','Tran Thi Hong','Tham','22/4/1986','Nu','Tay Ninh','K13')
INSERT INTO HOCVIEN VALUES('K1311','Tran Minh','Thuc','04/04/1986','Nam','TpHCM','K13')
INSERT INTO HOCVIEN VALUES('K1312','Nguyen Thi Kim','Yen','09/07/1986','Nu','TpHCM','K13')

-- KETQUATHI
INSERT INTO KETQUATHI VALUES('K1101','CSDL',1,'20/7/2006',10,'Dat')
INSERT INTO KETQUATHI VALUES('K1101','CTDLGT',1,'28/12/2006',9,'Dat')
INSERT INTO KETQUATHI VALUES('K1101','THDC',1,'20/5/2006',9,'Dat')
INSERT INTO KETQUATHI VALUES('K1101','CTRR',1,'13/5/2006',9.5,'Dat')
INSERT INTO KETQUATHI VALUES('K1102','CSDL',1,'20/7/2006',4,'Khong Dat')
INSERT INTO KETQUATHI VALUES('K1102','CSDL',2,'27/7/2006',4.25,'Khong Dat')
INSERT INTO KETQUATHI VALUES('K1102','CSDL',3,'08/10/2006',4.5,'Khong Dat')
INSERT INTO KETQUATHI VALUES('K1102','CTDLGT',1,'28/12/2006',4.5,'Khong Dat')
INSERT INTO KETQUATHI VALUES('K1102','CTDLGT',2,'01/05/2007',4,'Khong Dat')
INSERT INTO KETQUATHI VALUES('K1102','CTDLGT',3,'15/1/2007',6,'Dat')
INSERT INTO KETQUATHI VALUES('K1102','THDC',1,'20/5/2006',5,'Dat')
INSERT INTO KETQUATHI VALUES('K1102','CTRR',1,'13/5/2006',7,'Dat')
INSERT INTO KETQUATHI VALUES('K1103','CSDL',1,'20/7/2006',3.5,'Khong Dat')
INSERT INTO KETQUATHI VALUES('K1103','CSDL',2,'27/7/2006',8.25,'Dat')
INSERT INTO KETQUATHI VALUES('K1103','CTDLGT',1,'28/12/2006',7,'Dat')
INSERT INTO KETQUATHI VALUES('K1103','THDC',1,'20/5/2006',8,'Dat')
INSERT INTO KETQUATHI VALUES('K1103','CTRR',1,'13/5/2006',6.5,'Dat')
INSERT INTO KETQUATHI VALUES('K1104','CSDL',1,'20/7/2006',3.75,'Khong Dat')
INSERT INTO KETQUATHI VALUES('K1104','CTDLGT',1,'28/12/2006',4,'Khong Dat')
INSERT INTO KETQUATHI VALUES('K1104','THDC',1,'20/5/2006',4,'Khong Dat')
INSERT INTO KETQUATHI VALUES('K1104','CTRR',1,'13/5/2006',4,'Khong Dat')
INSERT INTO KETQUATHI VALUES('K1104','CTRR',2,'20/5/2006',3.5,'Khong Dat')
INSERT INTO KETQUATHI VALUES('K1104','CTRR',3,'30/6/2006',4,'Khong Dat')
INSERT INTO KETQUATHI VALUES('K1201','CSDL',1,'20/7/2006',6,'Dat')
INSERT INTO KETQUATHI VALUES('K1201','CTDLGT',1,'28/12/2006',5,'Dat')
INSERT INTO KETQUATHI VALUES('K1201','THDC',1,'20/5/2006',8.5,'Dat')
INSERT INTO KETQUATHI VALUES('K1201','CTRR',1,'13/5/2006',9,'Dat')
INSERT INTO KETQUATHI VALUES('K1202','CSDL',1,'20/7/2006',8,'Dat')
INSERT INTO KETQUATHI VALUES('K1202','CTDLGT',1,'28/12/2006',4,'Khong Dat')
INSERT INTO KETQUATHI VALUES('K1202','CTDLGT',2,'01/05/2007',5,'Dat')
INSERT INTO KETQUATHI VALUES('K1202','THDC',1,'20/5/2006',4,'Khong Dat')
INSERT INTO KETQUATHI VALUES('K1202','THDC',2,'27/5/2006',4,'Khong Dat')
INSERT INTO KETQUATHI VALUES('K1202','CTRR',1,'13/5/2006',3,'Khong Dat')
INSERT INTO KETQUATHI VALUES('K1202','CTRR',2,'20/5/2006',4,'Khong Dat')
INSERT INTO KETQUATHI VALUES('K1202','CTRR',3,'30/6/2006',6.25,'Dat')
INSERT INTO KETQUATHI VALUES('K1203','CSDL',1,'20/7/2006',9.25,'Dat')
INSERT INTO KETQUATHI VALUES('K1203','CTDLGT',1,'28/12/2006',9.5,'Dat')
INSERT INTO KETQUATHI VALUES('K1203','THDC',1,'20/5/2006',10,'Dat')
INSERT INTO KETQUATHI VALUES('K1203','CTRR',1,'13/5/2006',10,'Dat')
INSERT INTO KETQUATHI VALUES('K1204','CSDL',1,'20/7/2006',8.5,'Dat')
INSERT INTO KETQUATHI VALUES('K1204','CTDLGT',1,'28/12/2006',6.75,'Dat')
INSERT INTO KETQUATHI VALUES('K1204','THDC',1,'20/5/2006',4,'Khong Dat')
INSERT INTO KETQUATHI VALUES('K1204','CTRR',1,'13/5/2006',6,'Dat')
INSERT INTO KETQUATHI VALUES('K1301','CSDL',1,'20/12/2006',4.25,'Khong Dat')
INSERT INTO KETQUATHI VALUES('K1301','CTDLGT',1,'25/7/2006',8,'Dat')
INSERT INTO KETQUATHI VALUES('K1301','THDC',1,'20/5/2006',7.75,'Dat')
INSERT INTO KETQUATHI VALUES('K1301','CTRR',1,'13/5/2006',8,'Dat')
INSERT INTO KETQUATHI VALUES('K1302','CSDL',1,'20/12/2006',6.75,'Dat')
INSERT INTO KETQUATHI VALUES('K1302','CTDLGT',1,'25/7/2006',5,'Dat')
INSERT INTO KETQUATHI VALUES('K1302','THDC',1,'20/5/2006',8,'Dat')
INSERT INTO KETQUATHI VALUES('K1302','CTRR',1,'13/5/2006',8.5,'Dat')
INSERT INTO KETQUATHI VALUES('K1303','CSDL',1,'20/12/2006',4,'Khong Dat')
INSERT INTO KETQUATHI VALUES('K1303','CTDLGT',1,'25/7/2006',4.5,'Khong Dat')
INSERT INTO KETQUATHI VALUES('K1303','CTDLGT',2,'08/07/2006',4,'Khong Dat')
INSERT INTO KETQUATHI VALUES('K1303','CTDLGT',3,'15/8/2006',4.25,'Khong Dat')
INSERT INTO KETQUATHI VALUES('K1303','THDC',1,'20/5/2006',4.5,'Khong Dat')
INSERT INTO KETQUATHI VALUES('K1303','CTRR',1,'13/5/2006',3.25,'Khong Dat')
INSERT INTO KETQUATHI VALUES('K1303','CTRR',2,'20/5/2006',5,'Dat')
INSERT INTO KETQUATHI VALUES('K1304','CSDL',1,'20/12/2006',7.75,'Dat')
INSERT INTO KETQUATHI VALUES('K1304','CTDLGT',1,'25/7/2006',9.75,'Dat')
INSERT INTO KETQUATHI VALUES('K1304','THDC',1,'20/5/2006',5.5,'Dat')
INSERT INTO KETQUATHI VALUES('K1304','CTRR',1,'13/5/2006',5,'Dat')
INSERT INTO KETQUATHI VALUES('K1305','CSDL',1,'20/12/2006',9.25,'Dat')
INSERT INTO KETQUATHI VALUES('K1305','CTDLGT',1,'25/7/2006',10,'Dat')
INSERT INTO KETQUATHI VALUES('K1305','THDC',1,'20/5/2006',8,'Dat')
INSERT INTO KETQUATHI VALUES('K1305','CTRR',1,'13/5/2006',10,'Dat')

-----------------
---I)Câu 1: Tạo quan hệ và khai báo tất cả các ràng buộc khóa chính, khóa ngoại. Thêm vào 3 thuộc tính GHICHU, DIEMTB, XEPLOAI cho quan hệ HOCVIEN. 
ALTER TABLE HOCVIEN ADD GHICHU NVARCHAR(50) ,  DIEMTB NUMERIC(4,2) , XEPLOAI NVARCHAR(10)

---I)Câu 2:Mã học viên là một chuỗi 5 ký tự, 3 ký tự đầu là mã lớp, 2 ký tự cuối cùng là số thứ tự học viên trong lớp. VD: “K1101” 
CREATE TRIGGER TRG_CHECK_MAHV ON HOCVIEN
FOR INSERT, UPDATE 
AS
BEGIN
	DECLARE @SISO INT, @MAHV VARCHAR(5), @MALOP VARCHAR(3)

	SELECT @MAHV = MAHV, @MALOP = MALOP FROM INSERTED
	SELECT @SISO = SISO FROM LOP WHERE LOP.MALOP = @MALOP

	IF LEFT(@MAHV,3) <> @MALOP
	BEGIN
		PRINT('3 ki tu dau phai la ma lop')
		ROLLBACK TRANSACTION
	END
	
	ELSE IF CAST(RIGHT(@MAHV, 2) AS INT) NOT BETWEEN 1 AND @SISO
	BEGIN
		PRINT('2 ki tu cuoi phai la stt hoc vien trong lop')
		ROLLBACK TRANSACTION
	END
END

---I) Câu 3:Thuộc tính GIOITINH chỉ có giá trị là “Nam” hoặc “Nu”.
ALTER TABLE HOCVIEN ADD CONSTRAINT ck_gioitinhHV CHECK ( GIOITINH IN ('Nam','Nu'))
ALTER TABLE GIAOVIEN ADD CONSTRAINT ck_gioitinhGV CHECK ( GIOITINH IN ('Nam','Nu'))

---I)Câu 4:Điểm số của một lần thi có giá trị từ 0 đến 10 và cần lưu đến 2 số lẽ (VD: 6.22).
ALTER TABLE KETQUATHI ADD CONSTRAINT CK_DIEM CHECK (DIEM >= 0 AND DIEM <= 10 AND DIEM = ROUND(DIEM, 2))

---I)Câu 5:Kết quả thi là “Dat” nếu điểm từ 5 đến 10  và “Khong dat” nếu điểm nhỏ hơn 5.
ALTER TABLE KETQUATHI ADD CONSTRAINT CK_KQUA CHECK ( 
	(DIEM >= 5 AND DIEM <= 10 AND KQUA ='Dat') 
	OR
	(DIEM < 5 AND KQUA  = 'Khong Dat')
)

---I)Câu 6 : Học viên thi một môn tối đa 3 lần.
ALTER TABLE KETQUATHI ADD CONSTRAINT CK_LANTHI CHECK ( LANTHI <= 3)

---I)Câu 7:  Học kỳ chỉ có giá trị từ 1 đến 3
ALTER TABLE GIANGDAY ADD CONSTRAINT CK_HOCKY CHECK ( HOCKY BETWEEN 1 AND 3)

---I)Câu 8: Học vị của giáo viên chỉ có thể là “CN”, “KS”, “Ths”, ”TS”, ”PTS”
ALTER TABLE GIAOVIEN ADD CONSTRAINT CHECK_HOCVI CHECK (HOCVI IN ('CN', 'KS', 'Ths', 'TS', 'PTS'))

---I)Câu 9:Lớp trưởng của một lớp phải là học viên của lớp đó
CREATE TRIGGER TRG_CHECK_LOPTRUONG
ON LOP
FOR INSERT, UPDATE
AS
BEGIN
    IF EXISTS (
        SELECT 1
        FROM INSERTED I
        LEFT JOIN HOCVIEN HV ON I.TRGLOP = HV.MAHV AND I.MALOP = HV.MALOP
        WHERE HV.MAHV IS NULL
    )
    BEGIN
        PRINT('Error : Lớp trưởng phải là học viên của lớp đó!');
        ROLLBACK TRANSACTION; 
    END
END

--I)Câu 10:Trưởng khoa phải là giáo viên thuộc khoa và có học vị “TS” hoặc “PTS”. 
CREATE TRIGGER TRG_CHECK_TRUONGKHOA
ON KHOA
FOR INSERT, UPDATE
AS
BEGIN
    IF EXISTS (
        SELECT 1
        FROM INSERTED I
        LEFT JOIN GIAOVIEN GV ON I.TRGKHOA = GV.MAGV AND I.MAKHOA = GV.MAKHOA
        WHERE GV.MAGV IS NULL OR (GV.HOCVI NOT IN ('TS' , 'PTS')) 
    ) 
    BEGIN
        PRINT('Error : Trưởng khoa phải là giáo viên thuộc khoa và có học vị "TS" hoặc "PTS"');
        ROLLBACK TRANSACTION; 
    END
END

---I)Câu 11:Học viên ít nhất là 18 tuổi.
ALTER TABLE HOCVIEN ADD CONSTRAINT CK_TUOI CHECK ( YEAR(GETDATE()) - YEAR(NGSINH) >= 18)

---I)Câu 12: Giảng dạy một môn học ngày bắt đầu (TUNGAY) phải nhỏ hơn ngày kết thúc (DENNGAY).
ALTER TABLE GIANGDAY ADD CONSTRAINT CHK_TUNGAY_DENNGAY CHECK (TUNGAY < DENNGAY);
-- Câu 12 : DATABASE gốc thầy nhập sai định dạng ngày  (TUNGAY 1/9/2006 , DENNGAY 17/05/2006)

---I)Câu 13:Giáo viên khi vào làm ít nhất là 22 tuổi.
ALTER TABLE GIAOVIEN ADD CONSTRAINT CK_TUOIVAOLAM CHECK ( YEAR(NGVL)  - YEAR(NGSINH) >=22)

---I)Câu 14: Tất cả các môn học đều có số tín chỉ lý thuyết và tín chỉ thực hành chênh lệch nhau không quá 3. 
ALTER TABLE MONHOC ADD CONSTRAINT CHECK_TINCHI CHECK (TCLT - TCTH <= 3)

---I)Câu 15:Học viên chỉ được thi một môn học nào đó khi lớp của học viên đã học xong môn học này.
CREATE TRIGGER TRG_CHECK_NGAYTHIHOPLE
ON KETQUATHI
FOR INSERT, UPDATE
AS
BEGIN
    DECLARE @MAHV CHAR(5), @MAMH VARCHAR(10), @MALOP CHAR(3), @NGTHI DATETIME;

    SELECT @MAHV = MAHV, @MAMH = MAMH, @NGTHI = NGTHI
    FROM INSERTED;

    SELECT @MALOP = MALOP FROM HOCVIEN WHERE MAHV = @MAHV;

    IF NOT EXISTS (
        SELECT 1
        FROM GIANGDAY
        WHERE MALOP = @MALOP
        AND MAMH = @MAMH
        AND DENNGAY <= @NGTHI  
    )
    BEGIN
        PRINT('Học viên chưa được phép thi môn này vì lớp chưa học xong môn này.');
        ROLLBACK TRANSACTION;
    END
END;

---I)Câu 16:Mỗi học kỳ của một năm học, một lớp chỉ được học tối đa 3 môn.
CREATE TRIGGER CHECK_MONHOCTOIDA
ON GIANGDAY
FOR INSERT, UPDATE
AS
BEGIN
    IF EXISTS (
        SELECT 1
        FROM (
            SELECT MALOP, HOCKY, NAM, COUNT(*) AS SoMon
            FROM GIANGDAY
            WHERE MALOP IN (SELECT MALOP FROM INSERTED)
            AND HOCKY IN (SELECT HOCKY FROM INSERTED)
            AND NAM IN (SELECT NAM FROM INSERTED)
            GROUP BY MALOP, HOCKY, NAM
            HAVING COUNT(*) > 3
        ) AS CheckCondition
    )
    BEGIN
         PRINT ('Một lớp chỉ được học tối đa 3 môn trong một học kỳ của một năm học.');
        ROLLBACK TRANSACTION;
       
    END
END;

---I)Câu 17:Sỉ số của một lớp bằng với số lượng học viên thuộc lớp đó
CREATE TRIGGER TRG_SISO
ON HOCVIEN
FOR INSERT, DELETE , UPDATE
AS
BEGIN
    UPDATE LOP
    SET SISO = (
        SELECT COUNT(*)
        FROM HOCVIEN
        WHERE HOCVIEN.MALOP = LOP.MALOP
    )
    WHERE MALOP IN (
        SELECT DISTINCT MALOP FROM INSERTED
        UNION
        SELECT DISTINCT MALOP FROM DELETED
    );
END

---I)Câu 18: Trong quan hệ DIEUKIEN giá trị của thuộc tính MAMH và MAMH_TRUOC trong cùng một bộ 
--không được giống nhau (“A”,”A”) và cũng không tồn tại hai bộ (“A”,”B”) và (“B”,”A”). 
CREATE TRIGGER TRG_DIEUKIEN 
ON DIEUKIEN
FOR INSERT, UPDATE
AS
BEGIN
    IF EXISTS (
        SELECT 1
        FROM INSERTED
        WHERE MAMH = MAMH_TRUOC
    )
    BEGIN
        PRINT 'MAMH và MAMH_TRUOC không được giống nhau.';
        ROLLBACK TRANSACTION;
        RETURN;
    END;

    IF EXISTS (
        SELECT 1
        FROM INSERTED I
        JOIN DIEUKIEN D ON I.MAMH = D.MAMH_TRUOC AND I.MAMH_TRUOC = D.MAMH
    )
    BEGIN
        PRINT 'Không được phép tồn tại bộ ngược chiều (A, B) và (B, A).';
        ROLLBACK TRANSACTION;
        RETURN;
    END;
END;

---I)Câu 19:Các giáo viên có cùng học vị, học hàm, hệ số lương thì mức lương bằng nhau.
CREATE TRIGGER TRG_GIAOVIEN_MUCLUONG
ON GIAOVIEN
FOR INSERT, UPDATE
AS
BEGIN
    IF EXISTS (
        SELECT 1
        FROM GIAOVIEN G1
        JOIN (SELECT * FROM INSERTED) I ON 
            G1.HOCVI = I.HOCVI 
            AND G1.HOCHAM = I.HOCHAM
            AND G1.HESO = I.HESO
            AND G1.MUCLUONG <> I.MUCLUONG
    )
    BEGIN
        PRINT 'Error: Giáo viên có cùng Học vị, Học hàm, Hệ số lương phải có mức lương bằng nhau.';
        ROLLBACK TRANSACTION;
        RETURN;
    END;
END;

---I)Câu 20: Học viên chỉ được thi lại (lần thi >1) khi điểm của lần thi trước đó dưới 5. 
CREATE TRIGGER TRG_KETQUATHI_LANTHI
ON KETQUATHI
FOR INSERT, UPDATE
AS
BEGIN
    IF EXISTS (
        SELECT 1
        FROM INSERTED I
        WHERE I.LANTHI > 1
          AND EXISTS (
              SELECT 1
              FROM KETQUATHI KQ
              WHERE KQ.MAHV = I.MAHV
                AND KQ.MAMH = I.MAMH
                AND KQ.LANTHI = I.LANTHI - 1
                AND KQ.DIEM >= 5
          )
    )
    BEGIN
        PRINT 'Error: Học viên chỉ được thi lại (Lần thi > 1) khi điểm của lần thi trước đó dưới 5.';
        ROLLBACK TRANSACTION;
        RETURN;
    END;
END;

---I)Câu 21: Ngày thi của lần thi sau phải lớn hơn ngày thi của lần thi trước (cùng học viên, cùng môn học).
CREATE TRIGGER TRG_KETQUATHI_NGTHI
ON KETQUATHI
FOR INSERT, UPDATE
AS
BEGIN
    IF EXISTS (
        SELECT 1
        FROM INSERTED I
        WHERE EXISTS (
            SELECT 1
            FROM KETQUATHI KQ
            WHERE KQ.MAHV = I.MAHV
              AND KQ.MAMH = I.MAMH
              AND KQ.LANTHI = I.LANTHI - 1
              AND KQ.NGTHI >= I.NGTHI
        )
    )
    BEGIN
        PRINT 'Error: Ngày thi của lần thi sau phải lớn hơn ngày thi của lần thi trước (cùng học viên, cùng môn học).';
        ROLLBACK TRANSACTION;
        RETURN;
    END;
END;

---I)Câu 22:Học viên chỉ được thi những môn mà lớp của học viên đó đã học xong. 
CREATE TRIGGER TRG_KETQUATHI_MONHOC
ON KETQUATHI
FOR INSERT, UPDATE
AS
BEGIN
    IF EXISTS (
        SELECT 1
        FROM INSERTED I
        JOIN HOCVIEN HV ON I.MAHV = HV.MAHV
        JOIN GIANGDAY GD ON HV.MALOP = GD.MALOP AND I.MAMH = GD.MAMH
        WHERE I.NGTHI < GD.DENNGAY
    )
    BEGIN
        PRINT 'Ràng buộc vi phạm: Học viên chỉ được thi những môn mà lớp đã học xong.';
        ROLLBACK TRANSACTION;
        RETURN;
    END;
END;

	---I)Câu 23: Khi phân công giảng dạy một môn học, phải xét đến thứ tự trước sau giữa các môn học (sau khi học 
	--xong những môn học phải học trước mới được học những môn liền sau). 
CREATE TRIGGER TRG_CHECK_MONHOC_TRUOC
ON GIANGDAY
FOR INSERT, UPDATE
AS
BEGIN
    DECLARE @MAMH NVARCHAR(10), @MALOP CHAR(3);


    SELECT @MAMH = MAMH, @MALOP = MALOP FROM INSERTED;

    IF EXISTS (
        SELECT 1
        FROM DIEUKIEN DK
        JOIN GIANGDAY GD ON GD.MAMH = DK.MAMH_TRUOC
        WHERE DK.MAMH = @MAMH
        AND GD.MALOP = @MALOP
        AND GD.NAM = (SELECT MAX(NAM) FROM GIANGDAY WHERE MALOP = GD.MALOP AND MAMH = DK.MAMH_TRUOC)
        AND GD.HOCKY < (SELECT MAX(HOCKY) FROM GIANGDAY WHERE MALOP = GD.MALOP AND MAMH = DK.MAMH_TRUOC)
    )
    BEGIN
        PRINT 'Error: Môn học phải học trước chưa hoàn thành.';
        ROLLBACK TRANSACTION;
        RETURN;
    END;
END;

---I)Câu 24:Giáo viên chỉ được phân công dạy những môn thuộc khoa giáo viên đó phụ trách.
CREATE TRIGGER TRG_CHECK_MONHOC_KHOA
ON GIANGDAY
FOR INSERT, UPDATE
AS
BEGIN
    DECLARE @MAGV CHAR(4), @MAMH VARCHAR(10);

    -- Lấy thông tin giáo viên và môn học từ bảng INSERTED
    SELECT @MAGV = MAGV, @MAMH = MAMH FROM INSERTED;

    IF EXISTS (
        SELECT 1
        FROM MONHOC MH
        JOIN GIAOVIEN GV ON GV.MAKHOA = MH.MAKHOA
        WHERE MH.MAMH = @MAMH
        AND GV.MAGV = @MAGV
    )
    BEGIN
        
        PRINT 'Giáo viên được phép dạy môn học này.';
    END
    ELSE
    BEGIN
      
        PRINT 'Lỗi: Giáo viên không được phân công dạy môn học này.';
        ROLLBACK TRANSACTION;
    END
END;


---II)Câu 1:Tăng hệ số lương thêm 0.2 cho những giáo viên là trưởng khoa. 
UPDATE  GIAOVIEN
SET HESO = HESO + 0.2
WHERE MAGV IN (SELECT TRGKHOA FROM KHOA)

---II)Câu 2: Cập nhật giá trị điểm trung bình tất cả các môn học  (DIEMTB) của mỗi học viên (tất cả các môn 
--học đều có hệ số 1 và nếu học viên thi một môn nhiều lần, chỉ lấy điểm của lần thi sau cùng). 
-- Cập nhật điểm trung bình (DIEMTB) cho học viên
UPDATE HOCVIEN
SET DIEMTB = (
    SELECT AVG(DIEM)
    FROM (
        SELECT DIEM
        FROM KETQUATHI KQT
        WHERE KQT.MAHV = HOCVIEN.MAHV
          AND KQT.LANTHI = (
              SELECT MAX(LANTHI)
              FROM KETQUATHI
              WHERE MAHV = KQT.MAHV
                AND MAMH = KQT.MAMH
          )
    ) AS LastExamScores
)

---III)Câu 3: Cập nhật giá trị cho cột GHICHU là “Cam thi” đối với trường hợp: học viên có một môn bất kỳ thi lần thứ 3 dưới 5 điểm.
UPDATE HOCVIEN
SET GHICHU = 'Cam thi'
WHERE MAHV IN (
    SELECT DISTINCT KQT.MAHV
    FROM KETQUATHI KQT
    WHERE KQT.LANTHI = 3
      AND KQT.DIEM < 5
)

---III)Câu 4:Cập nhật giá trị cho cột XEPLOAI trong quan hệ HOCVIEN như sau: 
-- Nếu DIEMTB >= 9 thì XEPLOAI =”XS” 
--Nếu  8 <= DIEMTB < 9 thì XEPLOAI = “G” 
--Nếu  6.5 <= DIEMTB < 8 thì XEPLOAI = “K” 
--Nếu  5  <= DIEMTB < 6.5 thì XEPLOAI = “TB” 
-- Nếu  DIEMTB < 5 thì XEPLOAI = ”Y”
UPDATE HOCVIEN
SET XEPLOAI = CASE 
                 WHEN DIEMTB >= 9 THEN 'XS'
                 WHEN DIEMTB >= 8 AND DIEMTB < 9 THEN 'G'
                 WHEN DIEMTB >= 6.5 AND DIEMTB < 8 THEN 'K'
                 WHEN DIEMTB >= 5 AND DIEMTB < 6.5 THEN 'TB'
                 WHEN DIEMTB < 5 THEN 'Y'
             END;



---III) Câu 1: In ra danh sách (mã học viên, họ tên, ngày sinh, mã lớp) lớp trưởng của các lớp.

SELECT HV.MAHV , HV.HO + ' ' + HV.TEN AS HOTEN , HV.NGSINH , HV.MALOP
FROM HOCVIEN HV
JOIN LOP L ON HV.MALOP = L.MALOP
WHERE L.TRGLOP = HV.MAHV

---III)Câu 2:In ra bảng điểm khi thi (mã học viên, họ tên , lần thi, điểm số) môn CTRR của lớp “K12”, sắp xếp  theo tên, họ học viên. 

SELECT HV.MAHV , HV.HO + ' ' + HV.TEN AS HOTEN , LANTHI ,DIEM
FROM HOCVIEN HV
JOIN KETQUATHI KQT ON HV.MAHV =KQT.MAHV
WHERE  HV.MALOP = 'K12' AND KQT.MAMH = 'CTRR'
ORDER BY HV.TEN , HV.HO

---III)Câu 3 :In ra danh sách những học viên (mã học viên, họ tên) và những môn học mà học viên đó thi lần thứ  nhất đã đạt. 
SELECT HV.MAHV , HV.HO + ' ' + HV.TEN AS HOTEN , KQT.MAMH
FROM HOCVIEN HV
JOIN KETQUATHI KQT ON KQT.MAHV = HV.MAHV
WHERE KQT.LANTHI = 1 AND KQT.KQUA = 'Dat'

---III)Câu 4:In ra danh sách học viên (mã học viên, họ tên) của lớp “K11” thi môn CTRR không đạt (ở lần thi 1). 
SELECT HV.MAHV , HV.HO + ' ' + HV.TEN AS HOTEN 
FROM HOCVIEN HV
JOIN KETQUATHI KQT ON KQT.MAHV = HV.MAHV
WHERE KQT.LANTHI = 1 AND KQT.MAMH = 'CTRR' AND HV.MALOP = 'K11' AND KQT.KQUA ='Khong Dat'

---III)Câu 5: * Danh sách học viên (mã học viên, họ tên) của lớp “K” thi môn CTRR không đạt (ở tất cả các lần thi).
SELECT  HV.MAHV , HV.HO , HV.TEN
FROM HOCVIEN HV
JOIN KETQUATHI KQT ON KQT.MAHV = HV.MAHV
WHERE HV.MALOP LIKE 'K%' AND KQT.MAMH = 'CTRR' AND KQT.KQUA = 'Khong dat'
GROUP BY HV.MAHV , HV.HO , HV.TEN
HAVING COUNT(KQT.KQUA) = (SELECT COUNT (KQT1.KQUA) FROM HOCVIEN HV1 JOIN KETQUATHI KQT1 ON KQT1.MAHV = HV1.MAHV 
WHERE HV1.MALOP LIKE 'K%' AND KQT1.MAMH = 'CTRR' AND HV.MAHV = HV1.MAHV GROUP BY HV1.MAHV , HV1.HO , HV1.TEN) 

SELECT HV.MAHV , HV.HO , HV.TEN
FROM HOCVIEN HV
JOIN KETQUATHI KQT ON KQT.MAHV  = HV.MAHV
WHERE HV.MALOP LIKE 'K%' AND KQT.MAMH = 'CTRR' 

EXCEPT
SELECT HV.MAHV , HV.HO , HV.TEN
FROM HOCVIEN HV
JOIN KETQUATHI KQT ON KQT.MAHV = HV.MAHV
WHERE HV.MALOP LIKE 'K%' AND KQT.MAMH = 'CTRR' AND  KQT.KQUA = 'Dat'



---III)Câu 6: Tìm tên những môn học mà giáo viên có tên “Tran Tam Thanh” dạy trong học kỳ 1 năm 2006
SELECT DISTINCT MH.TENMH 
FROM MONHOC MH
JOIN GIANGDAY GD ON MH.MAMH =GD.MAMH
JOIN GIAOVIEN GV ON GV.MAGV = GD.MAGV
WHERE GD.HOCKY = 1 AND GD.NAM = 2006 AND GV.HOTEN = 'Tran Tam Thanh'

---III)Câu 7: Tìm những môn học (mã môn học, tên môn học) mà giáo viên chủ nhiệm lớp “K11” dạy trong học kỳ 1 năm 2006.
SELECT MH.MAMH , MH.TENMH
FROM LOP L
JOIN GIANGDAY GD ON GD.MAGV = L.MAGVCN
JOIN MONHOC MH ON GD.MAMH = MH.MAMH
WHERE L.MALOP='K11' AND GD.NAM = 2006 AND GD.HOCKY = 1

---III)Câu 8:Tìm họ tên lớp trưởng của các lớp mà giáo viên có tên “Nguyen To Lan” dạy môn “Co So Du Lieu”.
SELECT HO , TEN
FROM GIANGDAY GD
JOIN GIAOVIEN GV ON GV.MAGV = GD.MAGV
JOIN MONHOC MH ON MH.MAMH = GD.MAMH
JOIN LOP L ON L.MALOP = GD.MALOP
JOIN HOCVIEN HV ON L.TRGLOP = HV.MAHV
WHERE GV.HOTEN = 'Nguyen To Lan' AND MH.TENMH = 'Co So Du Lieu'

---III)Câu 9: In ra danh sách những môn học (mã môn học, tên môn học) phải học liền trước môn “Co So Du Lieu”.
SELECT DK.MAMH_TRUOC ,MH2.TENMH
FROM DIEUKIEN DK
JOIN MONHOC MH1 ON MH1.MAMH = DK.MAMH
JOIN MONHOC MH2 ON MH2.MAMH = DK.MAMH_TRUOC
WHERE MH1.TENMH = 'Co So Du Lieu'

---III)Câu 10:Môn “Cau Truc Roi Rac” là môn bắt buộc phải học liền trước những môn học (mã môn học, tên môn học) nào. 
SELECT DK.MAMH ,MH1.TENMH
FROM DIEUKIEN DK
JOIN MONHOC MH1 ON MH1.MAMH = DK.MAMH
JOIN MONHOC MH2 ON MH2.MAMH = DK.MAMH_TRUOC
WHERE MH2.TENMH = 'Cau Truc Roi Rac'

---III)Câu 11:Tìm họ tên giáo viên dạy môn CTRR cho cả hai lớp “K11” và “K12” trong cùng học kỳ 1 năm 2006
SELECT gv.HOTEN
FROM GIANGDAY gd
JOIN GIAOVIEN gv ON gd.MAGV = gv.MAGV
JOIN LOP l ON l.MALOP = gd.MALOP
WHERE gd.NAM = 2006 AND gd.HOCKY = 1 AND gd.MALOP = 'K11'
INTERSECT
SELECT gv.HOTEN
FROM GIANGDAY gd
JOIN GIAOVIEN gv ON gd.MAGV = gv.MAGV
JOIN LOP l ON l.MALOP = gd.MALOP
WHERE gd.NAM = 2006 AND gd.HOCKY = 1 AND gd.MALOP = 'K12'

---III)Cấu 12: Tìm những học viên (mã học viên, họ tên) thi không đạt môn CSDL ở lần thi thứ 1 nhưng chưa thi lại môn này.
SELECT
	HV.MAHV, HV.HO , HV.TEN
FROM
	HOCVIEN HV , KETQUATHI KQT
WHERE
	HV.MAHV = KQT.MAHV
	AND KQT.MAMH = 'CSDL' AND KQT.LANTHI = 1 AND KQT.KQUA = 'Khong Dat'
	AND NOT EXISTS (SELECT * FROM KETQUATHI KQT1  WHERE KQT1.LANTHI > 1 AND KQT1.MAHV = HV.MAHV AND KQT1.MAMH = 'CSDL')


---III)Câu 13:Tìm giáo viên (mã giáo viên, họ tên) không được phân công giảng dạy bất kỳ môn học nào.
SELECT MAGV , HOTEN
FROM GIAOVIEN GV
WHERE NOT EXISTS(SELECT * FROM GIANGDAY GD WHERE GD.MAGV = GV.MAGV) 

---III)Câu 14:Tìm giáo viên (mã giáo viên, họ tên) không được phân công giảng dạy bất kỳ môn học nào thuộc khoa giáo viên đó phụ trách
SELECT MAGV , HOTEN
FROM GIAOVIEN GV
WHERE NOT EXISTS( 
	SELECT *
	FROM GIANGDAY GD
	JOIN MONHOC MH ON MH.MAMH = GD.MAMH
	WHERE GV.MAKHOA = MH.MAKHOA AND GV.MAGV = GD.MAGV
	)

---III)Câu 15:Tìm họ tên các học viên thuộc lớp “K11” thi một môn bất kỳ quá 3 lần vẫn “Khong dat” hoặc thi lần thứ 2 môn CTRR được 5 điểm
SELECT HO, TEN
FROM HOCVIEN HV
WHERE MALOP = 'K11' AND  (
EXISTS (
	SELECT *
	FROM KETQUATHI KQT 
	WHERE KQT.KQUA = 'Khong Dat' AND HV.MAHV = KQT.MAHV 
	GROUP BY KQT.MAHV 
	HAVING COUNT(*) > 3
)  
OR EXISTS ( 
	SELECT * 
	FROM KETQUATHI KQT1 
	WHERE HV.MAHV = KQT1.MAHV AND KQT1.LANTHI = 2 AND KQT1.MAMH = 'CTRR' AND KQT1.DIEM = 5
	)
)

---Câu 16: Tìm họ tên giáo viên dạy môn CTRR cho ít nhất hai lớp trong cùng một học kỳ của một năm học. 
SELECT HOTEN
FROM GIAOVIEN GV
WHERE EXISTS
(
    SELECT 1
    FROM GIANGDAY GD
    WHERE GD.MAGV = GV.MAGV AND GD.MAMH = 'CTRR'
    GROUP BY GD.MAGV, GD.HOCKY, GD.NAM
    HAVING COUNT(GD.MALOP) >= 2
)

---Câu 17: Danh sách học viên và điểm thi môn CSDL (chỉ lấy điểm của lần thi sau cùng). 
SELECT HV.MAHV , HO , TEN ,NGSINH , GIOITINH ,NOISINH , MALOP ,DIEM
FROM HOCVIEN HV
JOIN KETQUATHI KQT ON HV.MAHV = KQT.MAHV
WHERE KQT.MAMH = 'CSDL'
AND KQT.LANTHI = 
(
	SELECT MAX(LANTHI) 
	FROM KETQUATHI  
	WHERE MAMH = 'CSDL' AND MAHV = KQT.MAHV 
)

---Câu 18:Danh sách học viên và điểm thi môn “Co So Du Lieu” (chỉ lấy điểm cao nhất của các lần thi).
SELECT HV.MAHV , HO , TEN ,NGSINH , GIOITINH ,NOISINH , MALOP ,DIEM
FROM HOCVIEN HV
JOIN KETQUATHI KQT ON HV.MAHV = KQT.MAHV
WHERE KQT.MAMH = 'CSDL'
AND KQT.DIEM = 
(
	SELECT MAX(DIEM) 
	FROM KETQUATHI KQT1 
	JOIN MONHOC MH ON MH.MAMH = KQT1.MAMH
	WHERE MH.TENMH = 'Co So Du Lieu'  AND KQT1.MAHV = KQT.MAHV 
)

---Câu 19: Khoa nào (mã khoa, tên khoa) được thành lập sớm nhất. 
SELECT MAKHOA, TENKHOA
FROM KHOA
WHERE NGTLAP = (SELECT MIN(NGTLAP) FROM KHOA)

---Câu 20:Có bao nhiêu giáo viên có học hàm là “GS” hoặc “PGS”. 
SELECT COUNT(*) AS SOLUONG
FROM GIAOVIEN GV
WHERE HOCHAM IN ('GS' , 'PGS')

---Câu 21:Thống kê có bao nhiêu giáo viên có học vị là “CN”, “KS”, “Ths”, “TS”, “PTS” trong mỗi khoa. 
SELECT MAKHOA, HOCVI, COUNT(HOCVI) SOLUONG
FROM GIAOVIEN 
GROUP BY MAKHOA, HOCVI
ORDER BY MAKHOA

---Câu 22:Mỗi môn học thống kê số lượng học viên theo kết quả (đạt và không đạt)
--- mỗi hs chỉ có thể đạt hoặc không đạt nên xét lần thi cuối cùng
SELECT MAMH, KQUA, COUNT(MAHV) SOLUONG
FROM KETQUATHI A
WHERE NOT EXISTS (
	SELECT 1 
	FROM KETQUATHI B 
	WHERE A.MAHV = B.MAHV AND A.MAMH = B.MAMH AND A.LANTHI < B.LANTHI
)
GROUP BY MAMH, KQUA

---Câu 23:Tìm giáo viên (mã giáo viên, họ tên) là giáo viên chủ nhiệm của một lớp, đồng thời dạy cho lớp đó ít  nhất một môn học. 
SELECT DISTINCT GV.MAGV, GV.HOTEN
FROM LOP L
JOIN GIAOVIEN GV ON GV.MAGV = L.MAGVCN
JOIN GIANGDAY GD ON GD.MAGV = L.MAGVCN AND L.MALOP = GD.MALOP

---Câu 24:Tìm họ tên lớp trưởng của lớp có sỉ số cao nhất.
SELECT HO , TEN
FROM HOCVIEN HV
JOIN LOP L ON HV.MAHV = L.TRGLOP
WHERE L.SISO = (SELECT MAX(SISO) FROM LOP)

---Câu 25:Tìm họ tên những LOPTRG thi không đạt quá 3 môn (mỗi môn đều thi không đạt ở tất cả các lần thi).
-- Chỉ cần quan tâm lần  thi cuối cùng đạt hay không sẽ biết được học viên có qua môn hay không
SELECT TRGLOP , HO + ' '  + TEN AS HOTEN 
FROM HOCVIEN HV
JOIN LOP L ON L.TRGLOP = HV.MAHV
JOIN KETQUATHI KQT ON KQT.MAHV = L.TRGLOP 
WHERE LANTHI = (
	SELECT MAX(LANTHI)
	FROM KETQUATHI
	WHERE MAHV = KQT.MAHV AND MAMH = KQT.MAMH
	)
AND KQT.KQUA = 'Khong Dat'
GROUP BY TRGLOP , HO , TEN
HAVING COUNT(*) > 3


---Câu 26:Tìm học viên (mã học viên, họ tên) có số môn đạt điểm 9,10 nhiều nhất.
SELECT TOP 1 WITH TIES HV.MAHV , HO , TEN , COUNT(*) AS SOMON
FROM HOCVIEN HV
JOIN KETQUATHI KQT ON HV.MAHV = KQT.MAHV
WHERE ( KQT.DIEM >= 9)
GROUP BY HV.MAHV , HO , TEN 
ORDER BY COUNT(*) DESC

---Câu 27:Trong từng lớp, tìm học viên (mã học viên, họ tên) có số môn đạt điểm 9,10 nhiều nhất.
--Cách 1 having count
SELECT HV.MAHV , HV.HO + ' ' +HV.TEN AS HOTEN , COUNT(*) AS SOMON
FROM HOCVIEN HV
JOIN KETQUATHI KQT ON KQT.MAHV = HV.MAHV
WHERE KQT.DIEM >= 9
GROUP BY HV.MAHV , HO , TEN , MALOP
HAVING COUNT(*) >= ALL (
SELECT COUNT(*)
FROM KETQUATHI KQT1
JOIN HOCVIEN HV1 ON HV1.MAHV = KQT1.MAHV
WHERE HV1.MALOP = HV.MALOP AND KQT1.DIEM >= 9
GROUP BY  HV1.MAHV , HV1.HO , HV1.TEN)

--Cách 2 With As
WITH HocVienDiemCao AS (
    SELECT  HV.MAHV,HV.HO, HV.TEN,HV.MALOP,COUNT(*) AS SoMonDiemCao
    FROM  HOCVIEN HV
    JOIN KETQUATHI KQ ON HV.MAHV = KQ.MAHV
    WHERE  ( KQ.DIEM >= 9)
    GROUP BY HV.MAHV, HV.HO , HV.TEN , HV.MALOP
),
MaxDiemMoiLop AS 
(
    SELECT MALOP,Max(SoMonDiemCao) AS MaxMonDiemCao
    FROM  HocVienDiemCao
    GROUP BY MALOP 
)
	SELECT HVD.HO, HVD.TEN, HVD.MALOP  , MaxMonDiemCao
	FROM HocVienDiemCao HVD
	JOIN MaxDiemMoiLop MDL ON HVD.MALOP = MDL.MALOP AND HVD.SoMonDiemCao = MDL.MaxMonDiemCao;


---Câu 28:Trong từng học kỳ của từng năm, mỗi giáo viên phân công dạy bao nhiêu môn học, bao nhiêu lớp
SELECT  MAGV ,HOCKY , NAM , COUNT(DISTINCT MAMH) AS SOMON , COUNT( DISTINCT MALOP) AS SOLOP
FROM GIANGDAY GD
GROUP BY MAGV , HOCKY , NAM

---Câu 29: Trong từng học kỳ của từng năm, tìm giáo viên (mã giáo viên, họ tên) giảng dạy nhiều nhất. 
--C1 Rank() Over 
SELECT GV.MAGV , HOTEN , A.HOCKY , A.NAM 
FROM GIAOVIEN GV , 
(SELECT  MAGV ,HOCKY , NAM , RANK() OVER( PARTITION BY NAM , HOCKY ORDER BY COUNT(MAMH) DESC ) AS XEPHANG
FROM GIANGDAY GD 
GROUP BY MAGV , HOCKY , NAM) AS A
WHERE A.MAGV = GV.MAGV  AND XEPHANG = 1

--C2 : Having Count
SELECT GV.MAGV , GV.HOTEN , HOCKY , NAM , COUNT(*) AS SOMON 
FROM GIAOVIEN GV
JOIN GIANGDAY GD ON GD.MAGV = GV.MAGV
GROUP BY GV.MAGV , GV.HOTEN , HOCKY , NAM
HAVING COUNT(*) >= ALL (
	SELECT COUNT(*) 
	FROM GIANGDAY GD1 
	WHERE GD1.HOCKY = GD.HOCKY AND GD1.NAM = GD.NAM
	GROUP BY GD1.MAGV
 )

---Câu 30:Tìm môn học (mã môn học, tên môn học) có nhiều học viên thi không đạt (ở lần thi thứ 1) nhất. 
SELECT TOP 1 WITH TIES   KQT.MAMH , TENMH , COUNT(*) AS SOLANKHONGDAT
FROM KETQUATHI KQT
JOIN MONHOC MH ON KQT.MAMH = MH.MAMH
WHERE LANTHI = 1 AND KQT.KQUA = 'Khong Dat'
GROUP BY KQT.MAMH , TENMH 
ORDER BY COUNT(*) DESC

-- cách khác
SELECT    KQT.MAMH , TENMH 
FROM KETQUATHI KQT
JOIN MONHOC MH ON KQT.MAMH = MH.MAMH
WHERE LANTHI = 1 AND KQT.KQUA = 'Khong Dat'
GROUP BY KQT.MAMH , TENMH 
HAVING COUNT(*) = (
	SELECT MAX(KETQUA)
	FROM
	(
	SELECT MAMH , COUNT(*) AS KETQUA
	FROM KETQUATHI KQ1 WHERE KQ1.LANTHI = 1 AND KQ1.KQUA = 'Khong Dat' 
	GROUP BY KQ1.MAMH
	) AS A
	)

---Câu 31:Tìm học viên (mã học viên, họ tên) thi môn nào cũng đạt (chỉ xét lần thi thứ 1). 
SELECT DISTINCT  HV.MAHV , HO + ' ' + TEN AS HOTEN
FROM HOCVIEN HV
JOIN KETQUATHI KQT ON KQT.MAHV = HV.MAHV
WHERE LANTHI = 1 
GROUP BY HV.MAHV , HO , TEN 
HAVING COUNT(*) = (
	SELECT COUNT(*)
	FROM KETQUATHI KQT1 
	WHERE KQT1.MAHV = HV.MAHV AND KQT1.LANTHI = 1 AND KQT1.KQUA = 'Dat'
	GROUP BY KQT1.MAHV 
	)

---Câu 32: Tìm học viên (mã học viên, họ tên) thi môn nào cũng đạt (chỉ xét lần thi sau cùng). 
SELECT HV.MAHV, HV.HO + ' ' + HV.TEN AS HOTEN
FROM HOCVIEN HV
JOIN KETQUATHI KQT ON HV.MAHV = KQT.MAHV
WHERE KQT.LANTHI = (  --Tim lan thi sau cung o tung mon
    SELECT MAX(LANTHI)
    FROM KETQUATHI
    WHERE MAHV = HV.MAHV AND MAMH = KQT.MAMH
)
AND KQT.KQUA = 'Dat'
GROUP BY HV.MAHV, HV.HO, HV.TEN
HAVING COUNT(DISTINCT KQT.MAMH) = (
    SELECT COUNT(DISTINCT MAMH)
    FROM KETQUATHI KQT1
    WHERE KQT1.MAHV = HV.MAHV
    AND KQT1.LANTHI = (SELECT MAX(LANTHI) FROM KETQUATHI WHERE MAHV = HV.MAHV AND MAMH = KQT1.MAMH)
)
ORDER BY HV.MAHV;



---Câu 33:Tìm học viên (mã học viên, họ tên) đã thi tất cả các môn đều đạt (chỉ xét lần thi thứ 1). 
SELECT HV.MAHV , HO + ' ' + TEN AS HOTEN
FROM HOCVIEN HV
JOIN KETQUATHI KQT ON KQT.MAHV = HV.MAHV
WHERE LANTHI = 1 AND KQUA ='Dat'
GROUP BY HV.MAHV , HO , TEN
HAVING  COUNT(*) = (SELECT COUNT(*) FROM MONHOC )

---Câu 34 :Tìm học viên (mã học viên, họ tên) đã thi tất cả các môn đều đạt  (chỉ xét lần thi sau cùng). 
SELECT HV.MAHV , HO + ' ' + TEN AS HOTEN
FROM HOCVIEN HV
JOIN KETQUATHI KQT ON KQT.MAHV = HV.MAHV
WHERE KQT.LANTHI = (  --Tim lan thi sau cung o tung mon
    SELECT MAX(LANTHI)
    FROM KETQUATHI
    WHERE MAHV = HV.MAHV AND MAMH = KQT.MAMH
)
AND KQT.KQUA = 'Dat'
GROUP BY HV.MAHV , HO , TEN
HAVING  COUNT(DISTINCT KQT.MAMH) = (SELECT COUNT( MAMH) FROM MONHOC )

---Câu 35:Tìm học viên (mã học viên, họ tên) có điểm thi cao nhất trong từng môn (lấy điểm ở lần thi sau cùng).
--C1
SELECT HV.MAHV , HO + ' ' + TEN AS HOTEN , MAMH , DIEM
FROM HOCVIEN HV ,
(
SELECT MAHV , MAMH , DIEM, RANK() OVER(PARTITION BY MAMH  ORDER BY DIEM DESC) AS HANG
FROM KETQUATHI KQT
WHERE KQT.LANTHI = (  --Tim lan thi sau cung o tung mon
    SELECT MAX(LANTHI)
    FROM KETQUATHI KQ1
    WHERE KQ1.MAHV = KQT.MAHV AND KQ1.MAMH = KQT.MAMH
	)
	GROUP BY MAHV , MAMH ,DIEM

) AS A
WHERE HV.MAHV = A.MAHV AND HANG =1

--Cách tiếp cận 2 không dùng rank() PARTITION

SELECT HV.MAHV, HV.HO + ' ' + HV.TEN AS HOTEN, KQT.MAMH, KQT.DIEM
FROM HOCVIEN HV
JOIN KETQUATHI KQT ON HV.MAHV = KQT.MAHV
JOIN (
    -- Tìm điểm cao nhất của từng môn thi ở lần thi cuối cùng
    SELECT MAMH, MAX(DIEM) AS MAX_DIEM
    FROM KETQUATHI KQT1
    WHERE LANTHI = (
        SELECT MAX(LANTHI)
        FROM KETQUATHI
        WHERE MAHV = KQT1.MAHV AND MAMH = KQT1.MAMH
    )
    GROUP BY MAMH
) MaxDiem ON KQT.MAMH = MaxDiem.MAMH AND KQT.DIEM = MaxDiem.MAX_DIEM
WHERE KQT.LANTHI = (
    -- Đảm bảo chỉ xét lần thi cuối cùng
    SELECT MAX(LANTHI)
    FROM KETQUATHI
    WHERE MAHV = KQT.MAHV AND MAMH = KQT.MAMH
);

/*
WITH XEPHANG AS (SELECT  KQT.MAMH, MAX(DIEM) AS MAXDIEM
FROM HOCVIEN HV
JOIN KETQUATHI KQT ON HV.MAHV = KQT.MAHV
WHERE KQT.LANTHI = (  --Tim lan thi sau cung o tung mon
    SELECT MAX(LANTHI)
    FROM KETQUATHI KQ1
    WHERE KQ1.MAHV = KQT.MAHV AND KQ1.MAMH = KQT.MAMH
	)
GROUP BY KQT.MAMH 
)
SELECT HV.HO , HV.TEN , KQT.MAMH , KQT.DIEM
FROM HOCVIEN HV , XEPHANG , KETQUATHI KQT
WHERE KQT.LANTHI =  (  --Tim lan thi sau cung o tung mon
    SELECT MAX(LANTHI)
    FROM KETQUATHI KQ1
    WHERE KQ1.MAHV = KQT.MAHV AND KQ1.MAMH = KQT.MAMH
	) AND KQT.MAMH = XEPHANG.MAMH AND KQT.DIEM = XEPHANG.MAXDIEM AND HV.MAHV = KQT.MAHV
*/
	

