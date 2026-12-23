#include "CDuongThang.h"

CDuongThang::CDuongThang()
{
	a = 0;
	b = 0;
}

CDuongThang::CDuongThang(float  A, float B)
{
	a = A;
	b = B;
}

CDuongThang::CDuongThang(const CDuongThang& y)
{
	a = y.a;
	b = y.b;
}

istream& operator >> (istream& in, CDuongThang& d)
{
	cout << "Nhap a: ";
	in >> d.a;
	cout << "Nhap b: ";
	in >> d.b;
	return in;
}

ostream& operator << (ostream& out, CDuongThang y)
{
	out << "y = " << y.a << "x + " << y.b;
	out << endl;
	return out;
}

bool CDuongThang::operator==(const CDuongThang& y)
{
	return (a == y.a) && (b == y.b);
}

bool CDuongThang::operator!=(const CDuongThang& y)
{
	return !(*this == y);
}