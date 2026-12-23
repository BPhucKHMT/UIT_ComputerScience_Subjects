#include "CHinhThoi.h"

void CHinhThoi::Nhap()
{
	cout << "Nhap thong tin hinh thoi: " << endl;
	cout << "Nhap do dai canh a: ";
	cin >> a;
	cout << "Nhap duong cheo thu nhat d1: ";
	cin >> d1;
	cout << "Nhap duong cheo thu hai d2: ";
	cin >> d2;
}

void CHinhThoi::Xuat()
{
	cout << "Thong tin cua hinh thoi la: " << endl;
	cout << "Do dai canh a: " << a << endl;
	cout << "Do dai duong cheo d1: " << d1 << endl;
	cout << "Do dai duong cheo d2: " << d2 << endl;
}

float CHinhThoi::ChuVi()
{
	return 4 * a;
}

float CHinhThoi::DienTich()
{
	return 0.5 * (d1 * d2);
}