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
	cout << "Phuong thuc thiet lap mac dinh cua CDiem " << endl;
}

CDiem::CDiem(float X, float Y)
{
	x = X;
	y = Y;
	cout << "Phuong thuc thiet lap khi biet day du thong tin cua CDiem " << endl;
}

CDiem::CDiem(const CDiem& P)
{
	x = P.x;
	y = P.y;
	cout << "Phuong thuc thiet lap sao chep thong tin tu doi tuong khac cua CDiem" << endl;
}

CDiem:: ~CDiem()
{
	cout << "Phuong thuc pha huy " << endl;
}

