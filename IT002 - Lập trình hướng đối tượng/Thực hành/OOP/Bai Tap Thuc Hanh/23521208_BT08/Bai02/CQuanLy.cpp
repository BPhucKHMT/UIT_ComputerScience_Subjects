#include "CQuanLy.h"

void CQuanLy::Nhap()
{
	CNhanVien::Nhap();
	cout << "Nhap he so chuc vu: ";
	cin >> HeSoChucVu;
	cout << "Nhap muc thuong:";
	cin >> Thuong;
}

void CQuanLy::Xuat()
{
	cout << endl;
	cout << "Thong tin nhan vien quan ly " << endl;
	CNhanVien::Xuat();
	cout << "He so chuc vu la:  " << HeSoChucVu << endl;
	cout << "Muc thuong la: " <<fixed<<setprecision(2)<< Thuong << endl;
}

float CQuanLy::Luong()
{
	return LuongCoBan * HeSoChucVu + Thuong;
}

CNhanVien* CQuanLy::TimNhanVien(string hoten)
{
	if (HoTen.compare(hoten) == 0)
		return this;
	return NULL;
}