#include "CDiemKhongGian.h"

CDiemKhongGian::CDiemKhongGian()
{
	x = 0;
	y = 0;
	z = 0;
}

CDiemKhongGian::CDiemKhongGian(float X, float Y, float Z)
{
	x = X;
	y = Y;
	z = Z;
}

CDiemKhongGian::CDiemKhongGian(const CDiemKhongGian& P)
{
	x = P.x;
	y = P.y;
	z = P.z;
}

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
	out << "(" << p.x << "," << p.y << "," << p.z << ")" << endl;
	return out;
}

bool CDiemKhongGian::operator==(const CDiemKhongGian& P)
{
	return (x == P.x) && (y == P.y) && (z == P.z);
}

bool CDiemKhongGian::operator!=(const CDiemKhongGian& P)
{
	return !(*this == P);
}