#include "CDiemKhongGian.h"

istream& operator >> (istream& in, CDiemKhongGian& p)
{
	cout << "Nhap x ";
	in >> p.x;
	cout << "Nhap y ";
	in >> p.y;
	cout << "Nhap z ";
	in >> p.z;
	return in;
}

ostream& operator << (ostream& out, CDiemKhongGian p)
{
	out << "\nx = " << p.x;
	out << "\ny = " << p.y;
	out << "\nz = " << p.z;
	return out;
}