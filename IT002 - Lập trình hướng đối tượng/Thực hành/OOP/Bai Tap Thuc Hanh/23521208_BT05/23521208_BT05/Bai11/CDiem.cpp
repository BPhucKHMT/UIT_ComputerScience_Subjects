#include "CDiem.h"

void CDiem::SetX(float X)
{
	x = X;
}

void CDiem::SetY(float Y)
{
	y = Y;
}

CDiem::CDiem()
{
	x = 0;
	y = 0;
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

ostream& operator << (ostream& out, CDiem p)
{
	out << "(" << p.x << "," << p.y << ")";
	return out;
}


CDiem& CDiem:: operator=(const CDiem& P)
{
	x = P.x;
	y = P.y;
	return *this;
}


