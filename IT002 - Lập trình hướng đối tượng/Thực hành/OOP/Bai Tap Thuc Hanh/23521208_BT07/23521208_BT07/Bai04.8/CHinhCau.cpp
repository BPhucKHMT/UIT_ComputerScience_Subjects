#include "CHinhCau.h"
#include "CDiemKhongGian.h"


CHinhCau::CHinhCau()
{
	r = 1;
}

CHinhCau::CHinhCau(float X, float Y, float Z, float R)
{
	I = CDiemKhongGian(X, Y ,Z);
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

istream& operator >> (istream& in, CHinhCau& c)
{
	cout << "Nhap tam I " << endl;
	cin >> c.I;
	cout << "Nhap ban kinh ";
	in >> c.r;
	return in;
}

ostream& operator << (ostream& out, CHinhCau c)
{
	cout << "\nTam I";
	cout << c.I;
	out << "Ban kinh la " << c.r << endl;
	return out;
}

bool CHinhCau::operator==(const CHinhCau& P)
{
	return (I == P.I) && (r == P.r);
}

bool CHinhCau::operator!=(const CHinhCau& P)
{
	return !(*this == P);
}