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

ostream& operator << (ostream& out, CDuongThang y)
{
	out << "y = " << y.a << "x + " << y.b;
	return out;
}

CDuongThang& CDuongThang:: operator=(const CDuongThang& y)
{
	a = y.a;
	b = y.b;
	cout << "Phuong thuc gan thong tin tu doi tuong khac vao doi tuong hien tai" << endl;
	return *this;
}