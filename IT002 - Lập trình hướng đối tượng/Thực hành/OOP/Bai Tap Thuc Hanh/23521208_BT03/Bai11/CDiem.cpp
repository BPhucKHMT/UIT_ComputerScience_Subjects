#include "CDiem.h"

istream& operator >> (istream& in, CDiem& p)
{
	cout << "Nhap x ";
	in >> p.x;
	cout << "Nhap y ";
	in >> p.y;
	return in;
}

ostream& operator << (ostream& out, CDiem p)
{
	out << "\nx = " << p.x;
	out << "\ny = " << p.y << endl;
	return out;
}
