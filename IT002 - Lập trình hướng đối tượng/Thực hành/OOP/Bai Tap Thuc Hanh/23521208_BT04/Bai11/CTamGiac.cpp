#include "CTamGiac.h"
#include "CDiem.h"

CTamGiac::CTamGiac() // 3 diem duoc khoi tao bang contructor mac dinh cua CDiem 
{
	cout << "Phuong thuc thiet lap mac dinh cua CTamGiac " << endl;
}

CTamGiac::CTamGiac(float x1 =0 , float y1 = 0, float x2 =0 , float y2 = 0 , float x3 = 0 , float y3 = 0 )
{
	a.SetX(x1);
	a.SetY(y1);

	b.SetX(x2);
	b.SetY(y2);

	c.SetX(x3);
	c.SetY(y3);
	cout << "Phuong thuc thiet lap khi biet day du thong tin cua CTamGiac " << endl;
}

CTamGiac::CTamGiac(const CTamGiac& P)
{
	a = P.a;
	b = P.b;
	c = P.c;
	cout << "Phuong thuc thiet lap sao chep thong tin tu doi tuong khac cua CTamGiac  " << endl;
}

CTamGiac:: ~CTamGiac()
{
	cout << "Phuong thuc pha huy " << endl;
}