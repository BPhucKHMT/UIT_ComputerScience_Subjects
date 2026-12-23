#include "CPhanSo.h"

CPhanSo::CPhanSo()
{
	tu = 0;
	mau = 1;
}

CPhanSo::CPhanSo(int  T , int M)
{
	tu = T;
	mau = M;
}

CPhanSo::CPhanSo(const CPhanSo& ps)
{
	tu= ps.tu;
	mau = ps.mau;
}

ostream& operator << (ostream& out, CPhanSo ps)
{
	out << "Tu so = " << ps.tu << "\n";
	out << "Mau so = " << ps.mau;
	return out;
}

CPhanSo& CPhanSo:: operator= (const CPhanSo& ps)
{
	tu = ps.tu;
	mau = ps.mau;
	cout << "Phuong thuc gan thong tin tu doi tuong khac " << endl;
	return *this;
}