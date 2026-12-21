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

void PhanSo::RutGon()
{
	int a = abs(tu);
	int b = abs(mau);
	while (a * b != 0)
	{
		if (a > b)
			a = a - b;
		else
			b = b - a;
	}
	tu = tu / (a+b);
	mau = mau / (a+b);
}

PHANSO PhanSo::operator+( PHANSO ps2)
{
	PHANSO temp;
	temp.tu = this->tu * ps2.mau + ps2.tu * this->mau;
	temp.mau = this->mau * ps2.mau;
	temp.RutGon();
	return temp;
}

PHANSO PhanSo::operator-( PHANSO ps2)
{
	PHANSO temp;
	temp.tu = this->tu * ps2.mau - ps2.tu * this->mau;
	temp.mau = this->mau * ps2.mau;
	temp.RutGon(); 
	return temp;
}

PHANSO PhanSo::operator*( PHANSO ps2)
{
	PHANSO temp;
	temp.tu = this->tu * ps2.tu;
	temp.mau = this->mau * ps2.mau;
	temp.RutGon();
	return temp;
}

PHANSO PhanSo::operator/( PHANSO ps2)
{
	PHANSO temp;
	temp.tu = this->tu * ps2.mau;
	temp.mau = this->mau * ps2.tu;
	temp.RutGon();
	return temp;
}

