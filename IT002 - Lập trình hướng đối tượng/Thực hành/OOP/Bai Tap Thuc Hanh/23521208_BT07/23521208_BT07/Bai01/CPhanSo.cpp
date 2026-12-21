#include <iostream>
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

istream& operator >> (istream& in, CPhanSo& ps)
{
	cout << "Nhap tu ";
	in >> ps.tu;
	cout << "Nhap mau ";
	in >> ps.mau;
	return in;
}

ostream& operator << (ostream& out, CPhanSo ps)
{
	out << ps.tu << "/" << ps.mau;
	cout << endl;
	return out;
}

bool CPhanSo::operator==(const CPhanSo& ps) 
{
	return (tu * ps.mau == mau * ps.tu);
}

bool CPhanSo::operator!=(const CPhanSo& ps) 
{
	return (tu * ps.mau != mau * ps.tu);
}

bool CPhanSo::operator<(const CPhanSo& ps)
{
	return (tu * ps.mau < mau * ps.tu);
}

bool CPhanSo:: operator>(const CPhanSo& ps) 
{
	return (tu * ps.mau > mau * ps.tu);
}

bool CPhanSo::operator<=(const CPhanSo& ps) 
{
	return (tu * ps.mau <= mau * ps.tu);
}

bool CPhanSo::operator>=(const CPhanSo& ps) 
{
	return (tu * ps.mau >= mau * ps.tu);
}