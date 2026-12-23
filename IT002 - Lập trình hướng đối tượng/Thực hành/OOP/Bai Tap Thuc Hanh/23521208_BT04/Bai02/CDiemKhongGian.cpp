#include "CDiemKhongGian.h"

CDiemKhongGian::CDiemKhongGian()
{
	x = 0;
	y = 0;
	z = 0;
	cout << "Phuong thuc thiet lap mac dinh " << endl;
}

CDiemKhongGian::CDiemKhongGian(float X, float Y , float Z)
{
	x = y;
	y = Y;
	z = Z;
	cout << "Phuong thuc thiet lap khi biet day du thong tin " << endl;
}

CDiemKhongGian::CDiemKhongGian(const CDiemKhongGian& P)
{
	x = P.x;
	y = P.y;
	z = P.z;
	cout << "Phuong thuc thiet lap sao chep thong tin tu doi tuong khac " << endl;
}

CDiemKhongGian:: ~CDiemKhongGian()
{
	cout << "Phuong thuc pha huy " << endl;
}