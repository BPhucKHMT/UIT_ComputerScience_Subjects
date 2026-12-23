#include "CHinhCau.h"
#include "CDiemKhongGian.h"


CHinhCau::CHinhCau() 
{
	r = 1;
}

CHinhCau::CHinhCau(float X, float Y, float Z ,float R)
{
	I.x = X;
	I.y = Y;
	I.z = Z;
	//	I = CDiemKhongGian(x, y ,z);
	r = R;
}

CHinhCau::CHinhCau(const CHinhCau& P)
{
	/*I.x = P.I.x;
	I.y = P.I.y;
	I.z = P.I.z;*/
	I = P.I;
	r = P.r;
}

ostream& operator << (ostream& out, CHinhCau c)
{
	cout << "\nTam I";
	cout << c.I;
	out << "\nBan kinh la " << c.r << endl;
	return out;
}

CHinhCau& CHinhCau::operator=(const CHinhCau& P)
{
	I = P.I;
	//I = CDiemKhongGian(P.I);
	r = P.r;
	cout << "Phuong thuc gan thong tin tu doi tuong khac cua CHinhCau " << endl;
	return *this;
}