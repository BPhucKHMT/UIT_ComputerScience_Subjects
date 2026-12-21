#include "CDonThuc.h"

CDonThuc::CDonThuc()
{
	a = 0;
	n = 0;
	cout << "Phuong thuc thiet lap mac dinh " << endl;
}

CDonThuc::CDonThuc(float  A, int N)
{
	a = A;
	n = N;
	cout << "Phuong thuc thiet lap khi biet day du thong tin " << endl;
}

CDonThuc::CDonThuc(const CDonThuc& f)
{
	a = f.a;
	n = f.n;
	cout << "Phuong thuc thiet lap sao chep thong tin tu doi tuong khac " << endl;
}

CDonThuc:: ~CDonThuc()
{
	cout << "Phuong thuc pha huy " << endl;
}