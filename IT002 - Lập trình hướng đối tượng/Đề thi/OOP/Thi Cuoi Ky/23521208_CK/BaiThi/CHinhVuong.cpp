#include "CHinhVuong.h"

void CHinhVuong::Nhap()
{
	cout << "Nhap thong tin cua hinh vuong: " << endl;
	cout << "Nhap do dai canh a: ";
	cin >> a;
}

void CHinhVuong::Xuat()
{
	cout << "Thong tin cua hinh vuong la: " << endl;
	cout << "Do dai canh a: " << a << endl;
}

float CHinhVuong::ChuVi()
{
	return 4 * a;
}

float CHinhVuong::DienTich()
{
	return a * a;
}