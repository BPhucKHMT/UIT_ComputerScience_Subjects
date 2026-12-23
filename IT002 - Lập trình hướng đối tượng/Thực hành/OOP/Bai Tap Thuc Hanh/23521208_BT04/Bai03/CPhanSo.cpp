#include "CPhanSo.h"

CPhanSo::CPhanSo()
{
	tu = 0;
	mau = 1;
	cout << "Phuong thuc thiet lap mac dinh " << endl;
}

CPhanSo::CPhanSo(int  T , int M)
{
	tu = T;
	mau = M;
	cout << "Phuong thuc thiet lap khi biet day du thong tin " << endl;
}

CPhanSo::CPhanSo(const CPhanSo& ps)
{
	tu= ps.tu;
	mau = ps.mau;
	cout << "Phuong thuc thiet lap sao chep thong tin tu doi tuong khac " << endl;
}

CPhanSo:: ~CPhanSo()
{
	cout << "Phuong thuc pha huy " << endl;
}