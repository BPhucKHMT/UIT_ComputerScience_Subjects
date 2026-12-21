#include "CDienMatTroi.h"

void CDienMatTroi::Nhap()
{
	CNguonDien::Nhap();
	cout << "Nhap dien tich  ";
	cin >> DienTich;
}

void CDienMatTroi::Xuat()
{
	cout << "Thong tin nguon dien mat troi : " << endl;
	CNguonDien::Xuat();
	cout << "Dien tich la " << DienTich << endl;
}