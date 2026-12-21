#include "CSanXuat.h"


void CSanXuat::Nhap()
{
	CNhanVien::Nhap();
	cout << "Nhap so san pham: ";
	cin >>SoSanPham;
}

void CSanXuat::Xuat()
{
	cout << endl;
	cout << "Thong tin nhan vien san xuat " << endl;
	CNhanVien::Xuat();
	cout << "So san pham lam duoc la: " << SoSanPham << endl;
}

float CSanXuat::Luong()
{
	return LuongCoBan + (SoSanPham * 2000);
}

CNhanVien* CSanXuat::TimNhanVien(string hoten)
{
	if (HoTen.compare(hoten) == 0)
		return this;
	return NULL;
}