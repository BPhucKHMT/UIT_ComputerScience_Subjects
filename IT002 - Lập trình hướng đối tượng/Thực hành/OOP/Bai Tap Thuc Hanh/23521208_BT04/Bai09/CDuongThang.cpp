#include "CDuongThang.h"

CDuongThang::CDuongThang()
{
	a = 0;
	b = 0;
	cout << "Phuong thuc thiet lap mac dinh " << endl;
}

CDuongThang::CDuongThang(float  A, float B)
{
	a = A;
	b = B;
	cout << "Phuong thuc thiet lap khi biet day du thong tin " << endl;
}

CDuongThang::CDuongThang(const CDuongThang& y)
{
	a = y.a;
	b = y.b;
	cout << "Phuong thuc thiet lap sao chep thong tin tu doi tuong khac " << endl;
}

CDuongThang:: ~CDuongThang()
{
	cout << "Phuong thuc pha huy " << endl;
}