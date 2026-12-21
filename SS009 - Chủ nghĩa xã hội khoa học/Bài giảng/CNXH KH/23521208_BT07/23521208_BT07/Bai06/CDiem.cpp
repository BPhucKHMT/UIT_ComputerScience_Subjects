#include "CDiem.h"

CDiem::CDiem()
{
	x = 0.0;
	y = 0.0;
}

CDiem::CDiem(float X, float Y)
{
	x = X;
	y = Y;
}

CDiem::CDiem(const CDiem& P)
{
	x = P.x;
	y = P.y;
}

istream& operator >> (istream& in, CDiem& p)
{
	cout << "Nhap x ";
	in >> p.x;
	cout << "Nhap y ";
	in >> p.y;
	return in;
}

ostream& operator << (ostream& out,  const CDiem& p)
{
	out << "(" << p.x << "," << p.y << ")" << endl;
	return out;
}

bool CDiem::operator==(const CDiem& P)
{
	return (x == P.x) && (y == P.y);
}

bool CDiem::operator!=(const CDiem& P)
{
	return !(*this == P);
}