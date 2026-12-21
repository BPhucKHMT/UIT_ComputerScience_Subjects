#include "CDonThuc.h"

istream& operator >> (istream& in, CDonThuc& f)
{
	cout << "Nhap he so: ";
	in >> f.a;
	cout << "Nhap so mu: ";
	in >> f.n;
	return in;
}

ostream& operator << (ostream& out, CDonThuc f)
{
	out << "\nHe so: " << f.a;
	out << "\nSo mu: " << f.n;
	return out;
}