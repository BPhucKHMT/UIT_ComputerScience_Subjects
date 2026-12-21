#include "CHinhCau.h"
#include "CDiemKhongGian.h"


CHinhCau::CHinhCau() 
{
	r = 0;
	cout << "Phuong thuc thiet lap mac dinh cua CHinhCau " << endl;
}

CHinhCau::CHinhCau(float X, float Y, float Z ,float R)
{
	I.x = X;
	I.y = Y;
	I.z = Z;
	//	I = CDiemKhongGian(x, y ,z);
	r = R;
	cout << "Phuong thuc thiet lap khi biet day du thong tin cua CHinhCau " << endl;
}

CHinhCau::CHinhCau(const CHinhCau& P)
{
	I.x = P.I.x;
	I.y = P.I.y;
	I.z = P.I.z;
	//I = CDiemKhongGian(P.I);
	r = P.r;
	cout << "Phuong thuc thiet lap sao chep thong tin tu doi tuong khac cua CHinhCau  " << endl;
}

CHinhCau:: ~CHinhCau()
{
	cout << "Phuong thuc pha huy " << endl;
}