#include "CVanPhong.h"

void CVanPhong::Nhap()
{
	CNhanVien::Nhap();
	cout << "Nhap so ngay lam viec: ";
	cin >> SoNgayLamViec;
	cout << "Nhap khoang tro cap: ";
	cin >> TroCap;
}

void CVanPhong::Xuat()
{
	cout << endl;
	cout << "Thong tin nhan vien van phong " << endl;
	CNhanVien::Xuat();
	cout << "So ngay lam viec la: " << SoNgayLamViec << endl;
	cout << "Khoang tro cap la: " << TroCap << endl;
}

float CVanPhong::Luong()
{
	return LuongCoBan + (SoNgayLamViec * 100000) + TroCap;
}

CNhanVien* CVanPhong:: TimNhanVien(string hoten)
{
	if (HoTen.compare(hoten) == 0)
		return this;
	return NULL;
}