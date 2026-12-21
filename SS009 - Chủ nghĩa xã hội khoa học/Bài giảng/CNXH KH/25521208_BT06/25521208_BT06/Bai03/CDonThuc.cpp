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

istream& operator >> (istream& in, CDonThuc& f)
{
	cout << endl;
	cout << "Nhap he so: ";
	in >> f.a;
	cout << "Nhap so mu: ";
	in >> f.n;
	return in;
}

ostream& operator << (ostream& out, const CDonThuc& f)
{
	out << f.a << "x^" << f.n;
	out << endl;
	return out;
}

CDonThuc CDonThuc::operator*(CDonThuc& f)
{
	CDonThuc temp;
	temp.a = a * f.a;
	temp.n = n + f.n;
	return temp;
}

CDonThuc CDonThuc::operator/(CDonThuc& f)
{
	CDonThuc temp;
	temp.a = a / f.a;
	temp.n = n - f.n;
	return temp;
}


CDonThuc& CDonThuc::operator *= (const CDonThuc& f)
{
	a = a * f.a;
	n = n + f.n;
	return *this;
}

CDonThuc& CDonThuc::operator /= (const CDonThuc& f)
{
	a = a / f.a;
	n = n - f.n;
	return *this;
}