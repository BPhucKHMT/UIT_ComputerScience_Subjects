#include "CPhanSo.h"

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
	out << "Tu so = " << ps.tu << "\n";
	out << "Mau so = " << ps.mau;
	return out;
}