#include "CNgay.h"

CNgay::CNgay()
{
	ngay = 1;
	thang = 1;
	nam = 1;
	cout << "Phuong thuc thiet lap mac dinh " << endl;
}

CNgay::CNgay(int D , int M , int Y)
{
	ngay = D;
	thang = M;
	nam = Y;
	cout << "Phuong thuc thiet lap khi biet day du thong tin " << endl;
}

CNgay::CNgay(const CNgay& x)
{
	ngay = x.ngay;
	thang = x.thang;
	nam = x.nam;
	cout << "Phuong thuc thiet lap sao chep thong tin tu doi tuong khac " << endl;
}

CNgay:: ~CNgay()
{
	cout << "Phuong thuc pha huy " << endl;
}