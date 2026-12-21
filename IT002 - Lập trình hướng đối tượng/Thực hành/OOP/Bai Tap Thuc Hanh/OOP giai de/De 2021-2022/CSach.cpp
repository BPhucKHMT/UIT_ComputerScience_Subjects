#include "CSach.h"


void CSach::Nhap()
{
	cout << "Nhap ma sach: ";
	getline(cin, MaSach);
	cout << "Nhap ten sach: ";
	getline(cin, TenSach);
	cout << "Nhap nha xuat ban: ";
	getline(cin, NXB);
	cout << "Nhap so luong ";
	cin >> SoLuong;
	cout << "Nhap don gia ";
	cin >> DonGia;
}

void CSach::Xuat()
{
	cout << "Ma sach la: " << MaSach << endl;
	cout << "Ten sach la " << TenSach << endl;
	cout << "Nha Xuat ban la " << NXB << endl;
	cout << "So luong la " << SoLuong << endl;
	cout << "Don gia la " << DonGia << endl;
}