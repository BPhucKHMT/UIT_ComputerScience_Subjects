#include "CNhanVien.h"


void CNhanVien::Nhap()
{
	cout << "Nhap Ho Ten: ";
	getline(cin, HoTen);
	cout << "Nhap Ngay Sinh: ";
	getline(cin, NgaySinh);
	cout << "Nhap luong co ban: ";
	cin >> LuongCoBan;
}

void CNhanVien::Xuat()
{
	cout << "Ho ten nhan vien la: " << HoTen << endl;
	cout << "Ngay sinh Nhan vien la: " << NgaySinh << endl;
	cout << "Luong co ban cua nhan vien la: " << fixed <<setprecision(2) <<LuongCoBan << endl;
}

float CNhanVien::Luong()
{
	return 0;
}

CNhanVien* CNhanVien::TimNhanVien(string hoten)
{
	return NULL;
}