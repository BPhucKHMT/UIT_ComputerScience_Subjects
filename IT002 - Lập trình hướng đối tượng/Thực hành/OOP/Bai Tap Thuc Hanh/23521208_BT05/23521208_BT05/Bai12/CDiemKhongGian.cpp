#include "CDiemKhongGian.h"

CDiemKhongGian::CDiemKhongGian()
{
	x = 0;
	y = 0;
	z = 0;
}

CDiemKhongGian::CDiemKhongGian(float X, float Y, float Z)
{
	x = y;
	y = Y;
	z = Z;
}

CDiemKhongGian::CDiemKhongGian(const CDiemKhongGian& P)
{
	x = P.x;
	y = P.y;
	z = P.z;
}

ostream& operator << (ostream& out, CDiemKhongGian p)
{
	out << "(" << p.x << "," << p.y << "," << p.z << ")";
	return out;
}

CDiemKhongGian& CDiemKhongGian::operator= (const CDiemKhongGian& P)
{
	x = P.x;
	y = P.y;
	z = P.z;
	return *this;
}