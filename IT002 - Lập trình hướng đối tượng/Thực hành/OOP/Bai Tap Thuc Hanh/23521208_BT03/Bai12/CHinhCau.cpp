#include "CHinhCau.h"
#include "CDiemKhongGian.h"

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
	cout << "\nTam I la ";
	cout << c.I;
	out << "\nBan kinh la " << c.r << endl;
	return out;
}
