#include "CSoPhuc.h"

CSoPhuc::CSoPhuc()
{
	thuc = 0;
	ao = 0;
	cout << "Phuong thuc thiet lap mac dinh " << endl;
}

CSoPhuc::CSoPhuc(float  T, float A)
{
	thuc = T;
	ao = A;
	cout << "Phuong thuc thiet lap khi biet day du thong tin " << endl;
}

CSoPhuc::CSoPhuc(const CSoPhuc& x)
{
	thuc = x.thuc;
	ao = x.ao;
	cout << "Phuong thuc thiet lap sao chep thong tin tu doi tuong khac " << endl;
}

CSoPhuc:: ~CSoPhuc()
{
	cout << "Phuong thuc pha huy " << endl;
}