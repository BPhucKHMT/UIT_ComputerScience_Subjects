#include "CDonThuc.h"

CDonThuc::CDonThuc()
{
	a = 0;
	n = 0;
}

CDonThuc::CDonThuc(float  A, int N)
{
	a = A;
	n = N;
}

CDonThuc::CDonThuc(const CDonThuc& f)
{
	a = f.a;
	n = f.n;
}

ostream& operator << (ostream& out, CDonThuc f)
{
	out << f.a << "x^" << f.n;
	return out;
}

CDonThuc& CDonThuc:: operator=(const CDonThuc& f)
{
	a = f.a;
	n = f.n;
	cout << "Phuong thuc gan thong tin tu doi tuong khac vao doi tuong hien tai" << endl;
	return *this;
}