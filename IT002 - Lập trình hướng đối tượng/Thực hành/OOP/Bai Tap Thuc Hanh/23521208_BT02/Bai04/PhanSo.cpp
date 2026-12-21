
#include "PhanSo.h"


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

PHANSO PhanSo:: operator-( PHANSO ps2)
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

PHANSO operator/ ( PHANSO ps1, PHANSO ps2)
{
	PHANSO temp;
	temp.tu = ps1.tu * ps2.mau;
	temp.mau = ps1.mau * ps2.tu;
	temp.RutGon();
	return temp;
}

istream& operator >> (istream& in, PHANSO& a)
{

	cout << "Nhap tu ";
	in >> a.tu;
	cout << "Nhap mau ";
	in >> a.mau;
	return in;
}
ostream& operator << (ostream& out, PHANSO& a)
{
	out << a.tu << "/" << a.mau << "\n";
	return out;
}

PHANSO operator/(int a , PHANSO b )
{
	PHANSO temp;
	temp.tu = a * b.mau;
	temp.mau = b.tu ;
	
	return temp;
}