#include "CDuongThang.h"

istream& operator >> (istream& in, CDuongThang& d)
{
	cout << "Nhap a: ";
	in >> d.a;
	cout << "Nhap b: ";
	in >> d.b;
	cout << "Nhap c: ";
	in >> d.c;
	return in;
}

ostream& operator << (ostream& out, CDuongThang d)
{
	out << d.a << "^x+ " << d.b << "^y + " << d.c << "= 0";
	return out;
}

