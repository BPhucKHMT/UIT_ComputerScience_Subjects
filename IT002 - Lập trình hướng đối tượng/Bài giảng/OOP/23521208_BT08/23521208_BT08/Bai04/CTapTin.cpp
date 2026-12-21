#include "CTapTin.h"


void CTapTin::Nhap()
{
	
	cout << "Nhap ten tap tin: ";
	getline(cin, Ten);
	cout << "Ngay thang tao: ";
	getline(cin, NgayThangTaoLap);
	cout << "Dung luong: ";
	cin >> DungLuong;
	cin.ignore();
	
}

void CTapTin::Xuat()
{
	cout << "Ten tap tin la: " << Ten << endl;
	cout << "Ngay thang tao: " << NgayThangTaoLap << endl;
	cout << "Dung luong: " << DungLuong << endl;
}

float CTapTin::TongDungLuong()
{
	return DungLuong;
}

int CTapTin::DemTapTin()
{
	return 1;
}

int CTapTin::DemThuMuc()
{
	return 0;
}