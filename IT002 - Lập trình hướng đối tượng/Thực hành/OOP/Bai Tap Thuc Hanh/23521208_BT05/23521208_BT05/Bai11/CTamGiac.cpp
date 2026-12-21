#include "CTamGiac.h"
#include "CDiem.h"

CTamGiac::CTamGiac() // 3 diem duoc khoi tao bang contructor mac dinh cua CDiem 
{
	return;
}

CTamGiac::CTamGiac(float x1 =0 , float y1 = 0, float x2 =0 , float y2 = 0 , float x3 = 0 , float y3 = 0 )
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

CTamGiac& CTamGiac::operator=(const CTamGiac& P)
{
	a = P.a;
	b = P.b;
	c = P.c;
	cout << "Phuong thuc gan thong tin tu doi tuong khac " << endl;
	return *this;
}

ostream& operator << (ostream& out, CTamGiac t)
{
	cout << "\nDiem A";
	out << t.a << endl;
	cout << "Diem B";
	out << t.b << endl;
	cout << "Diem C";
	out << t.c;
	return out;
}