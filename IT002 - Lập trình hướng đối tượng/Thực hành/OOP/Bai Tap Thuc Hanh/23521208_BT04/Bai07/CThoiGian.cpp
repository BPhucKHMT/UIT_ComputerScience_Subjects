#include "CThoiGian.h"

CThoiGian::CThoiGian()
{
	Gio = 0;
	Phut = 0;
	Giay = 0;
	cout << "Phuong thuc thiet lap mac dinh " << endl;
}

CThoiGian::CThoiGian(int H, int M, int S)
{
	Gio = H;
	Phut = M;
	Giay = S;
	cout << "Phuong thuc thiet lap khi biet day du thong tin " << endl;
}

CThoiGian::CThoiGian(const CThoiGian& x)
{
	Gio = x.Gio;
	Phut = x.Phut;
	Giay = x.Giay;
	cout << "Phuong thuc thiet lap sao chep thong tin tu doi tuong khac " << endl;
}

CThoiGian:: ~CThoiGian()
{
	cout << "Phuong thuc pha huy " << endl;
}