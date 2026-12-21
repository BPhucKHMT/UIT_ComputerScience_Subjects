#include <iostream>
#include "PhanSo.h"
using namespace std;
typedef class PhanSo PHANSO;

void PhanSo::Nhap()
{
	cout << "Nhap tu ";
	cin >> this->tu;
	cout << "Nhap mau ";
	cin >> this->mau;
}

void PhanSo::Xuat()
{
	cout << "Tu so = " << this->tu << "\n";
	cout << "Mau so = " << this->mau;
}

int PhanSo::KiemTra()
{
	if (this->tu * this->mau > 0)
		return 1;
	else if (this->tu * this->mau < 0)
		return -1;
	return 0;
}