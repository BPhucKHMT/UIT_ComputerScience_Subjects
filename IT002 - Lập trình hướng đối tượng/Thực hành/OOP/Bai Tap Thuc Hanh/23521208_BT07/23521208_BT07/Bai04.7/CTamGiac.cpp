#include "CTamGiac.h"
#include "CDiem.h"

CTamGiac::CTamGiac() // 3 diem duoc khoi tao bang contructor mac dinh cua CDiem 
{
	return;
}

CTamGiac::CTamGiac(float x1 = 0, float y1 = 0, float x2 = 0, float y2 = 0, float x3 = 0, float y3 = 0)
{
	a.SetX(x1);
	a.SetY(y1);

	b.SetX(x2);
	b.SetY(y2);

	c.SetX(x3);
	c.SetY(y3);
}

CTamGiac::CTamGiac(const CTamGiac& P)
{
	a = P.a;
	b = P.b;
	c = P.c;
}

istream& operator >> (istream& in, CTamGiac& t)
{
	cout << "Nhap diem A " << endl;
	in >> t.a;
	cout << "Nhap diem B" << endl;
	in >> t.b;
	cout << "Nhao diem C" << endl;
	in >> t.c;
	return in;
}

ostream& operator << (ostream& out, CTamGiac t)
{
	cout << "\nDiem A";
	out << t.a ;
	cout << "Diem B";
	out << t.b  ;
	cout << "Diem C";
	out << t.c;
	out << endl;
	return out;
}

bool CTamGiac::operator==(const CTamGiac& t)
{
	return (a == t.a) && (b == t.b) && (c == t.c);
}

bool CTamGiac::operator!=(const CTamGiac& t)
{
	return !(*this == t);
}