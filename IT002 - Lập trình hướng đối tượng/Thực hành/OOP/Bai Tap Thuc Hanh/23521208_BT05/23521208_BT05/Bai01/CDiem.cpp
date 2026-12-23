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

ostream& operator << (ostream& out, CDiem p)
{
	out << "\nx = " << p.x;
	out << "\ny = " << p.y;
	return out;
}


CDiem& CDiem:: operator=(const CDiem& P)
{
	x = P.x;
	y = P.y;
	cout << "Phuong thuc gan thong tin tu doi tuong khac " << endl;
	return *this;
}