#include <iostream>
#include <cmath>
#include <iomanip>
#include "PhanSo.h"
using namespace std;

int main()
{
	PHANSO ps1 ,ps2;
	ps1.Nhap();
	ps2.Nhap();
	PHANSO kq = kq.TimPhanSoLonNhat(ps1, ps2);
	ps1.Xuat();
	ps2.Xuat();
	cout << "Phan so lon nhat la: ";
	kq.Xuat();
	return 0;

}