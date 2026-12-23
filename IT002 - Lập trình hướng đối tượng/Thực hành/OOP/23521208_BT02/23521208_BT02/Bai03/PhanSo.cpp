#include <iostream>
#include "PhanSo.h"
using namespace std;

void PhanSo::Nhap()
{
	cout << "Nhap tu ";
	cin >> tu;
	cout << "Nhap mau ";
	cin >> mau;
}

void PhanSo::Xuat()
{
	cout << tu << "/" << mau << "\n";
}

PHANSO PhanSo::TimPhanSoLonNhat(PHANSO ps1, PHANSO ps2)
{
	float kq1 = (float)ps1.tu / ps1.mau;
	float kq2 = (float)ps2.tu / ps2.mau;
	if (kq1 > kq2)
		return ps1;
	else if (kq1 < kq2)
		return ps2;
	return ps1; // neu 2 phan so bang nhau 
}