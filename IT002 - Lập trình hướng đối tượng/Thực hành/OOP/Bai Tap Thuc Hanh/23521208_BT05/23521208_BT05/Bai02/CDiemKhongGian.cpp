#include "CDiemKhongGian.h"

CDiemKhongGian::CDiemKhongGian()
{
	x = 0;
	y = 0;
	z = 0;
}

CDiemKhongGian::CDiemKhongGian(float X, float Y , float Z)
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

ostream& operator << (ostream& out, CDiemKhongGian p)
{
	out << "\nx = " << p.x;
	out << "\ny = " << p.y;
	out << "\nz = " << p.z;
	return out;
}

CDiemKhongGian& CDiemKhongGian::operator= (const CDiemKhongGian& P)
{
	x = P.x;
	y = P.y;
	z = P.z;
	cout << "Phuong thuc gan thong tin tu doi tuong khac " << endl;
	return *this;
}