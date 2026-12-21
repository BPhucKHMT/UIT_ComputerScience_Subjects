#include "CDuongTron.h"
#include "CDiem.h"

istream& operator >> (istream& in, CDuongTron& c)
{
	cout << "Nhap tam I " << endl;
	cin >> c.I;
	cout << "Nhap ban kinh ";
	in >> c.r;
	return in;
}

ostream& operator << (ostream& out, CDuongTron c)
{
	cout << "\nTam I la ";
	cout << c.I;
	out << "\nBan kinh la " << c.r << endl;
	return out;
}
