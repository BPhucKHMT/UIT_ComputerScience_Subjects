#include "CHonSo.h"

CHonSo::CHonSo()
{
	Tu = 0;
	Mau = 1;
	Nguyen = 0;
	cout << "Phuong thuc thiet lap mac dinh " << endl;
}

CHonSo::CHonSo(int  T, int M , int N)
{
	Tu = T;
	Mau = M;
	Nguyen = N;
	cout << "Phuong thuc thiet lap khi biet day du thong tin " << endl;
}

CHonSo::CHonSo(const CHonSo& x)
{
	Tu = x.Tu;
	Mau = x.Mau;
	Nguyen = x.Nguyen;
	cout << "Phuong thuc thiet lap sao chep thong tin tu doi Tuong khac " << endl;
}

CHonSo:: ~CHonSo()
{
	cout << "Phuong thuc pha huy " << endl;
}