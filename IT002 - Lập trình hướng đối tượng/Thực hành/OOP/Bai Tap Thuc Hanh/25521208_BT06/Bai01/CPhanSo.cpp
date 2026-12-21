#include "CPhanSo.h"

CPhanSo::CPhanSo()
{
	tu = 0;
	mau = 1;
}

CPhanSo::CPhanSo(int  T, int M)
{
	tu = T;
	mau = M;
}

CPhanSo::CPhanSo(const CPhanSo& ps)
{
	tu = ps.tu;
	mau = ps.mau;
}

void CPhanSo::RutGon()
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
	tu = tu / (a + b);
	mau = mau / (a + b);
}

CPhanSo operator+(CPhanSo ps1 , CPhanSo ps2)
{
	CPhanSo temp;
	temp.tu = ps1.tu * ps2.mau + ps2.tu *ps1.mau;
	temp.mau =ps1.mau * ps2.mau;
	temp.RutGon();
	return temp;
}

CPhanSo  operator-( CPhanSo ps1 , CPhanSo ps2)
{
	CPhanSo temp;
	temp.tu = ps1.tu * ps2.mau - ps2.tu *ps1.mau;
	temp.mau =ps1.mau * ps2.mau;
	temp.RutGon();
	return temp;
}

CPhanSo operator*(CPhanSo ps1 , CPhanSo ps2)
{
	CPhanSo temp;
	temp.tu = ps1.tu * ps2.tu;
	temp.mau =ps1.mau * ps2.mau;
	temp.RutGon();
	return temp;
}

CPhanSo operator/ (CPhanSo ps1 , CPhanSo ps2)
{
	CPhanSo temp;
	temp.tu = ps1.tu * ps2.mau;
	temp.mau = ps1.mau * ps2.tu;
	temp.RutGon();
	return temp;
}

istream& operator >> (istream& in, CPhanSo& a)
{

	cout << "Nhap tu ";
	in >> a.tu;
	cout << "Nhap mau ";
	in >> a.mau;
	return in;
}

ostream& operator << (ostream& out, CPhanSo& a)
{
	out << a.tu << "/" << a.mau << "\n";
	return out;
}

CPhanSo& CPhanSo::operator+= (const CPhanSo& ps )
{
	this->tu = this->tu * ps.mau + ps.tu * this->mau;
	this->mau = this->mau * ps.mau;
	(*this).RutGon();
	return *this;
}
CPhanSo& CPhanSo:: operator-= (const CPhanSo& ps)
{
	this->tu = this->tu * ps.mau - ps.tu * this->mau;
	this->mau = this->mau * ps.mau;
	(*this).RutGon();
	return *this;
}

CPhanSo& CPhanSo::operator*= (const CPhanSo& ps)
{
	this->tu = this->tu * ps.tu;
	this->mau = this->mau * ps.mau;
	(*this).RutGon();
	return *this;

}
CPhanSo& CPhanSo::operator/= (const CPhanSo& ps)
{
	this->tu = this->tu * ps.mau;
	this->mau = this->mau * ps.tu;
	(*this).RutGon();
	return *this;
}
