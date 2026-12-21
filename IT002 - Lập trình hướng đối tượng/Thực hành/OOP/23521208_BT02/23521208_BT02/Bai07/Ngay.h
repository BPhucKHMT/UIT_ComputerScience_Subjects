#pragma once
#pragma once
typedef class Ngay NGAY;
class Ngay
{
private:
	int ngay;
	int thang;
	int nam;
public:
	Ngay();
	Ngay(int, int, int);
	void Nhap();
	void Xuat();

	bool LaNamNhuan();
	int SoNgayToiDaTrongThang();
	int NgayNamNhuan(); // tra ve 366 hoac 365 ngay
	int STT_TrongNam();
	int STT(); // tinh tu ngay 1/1/1;
	NGAY TimNgay(int Nam, int stt);// tim ngay bt stt va nam
	NGAY TimNgay(int);// tim ngay bang cach dua vao 1 so TT
	NGAY NgayTruocDo();
};

