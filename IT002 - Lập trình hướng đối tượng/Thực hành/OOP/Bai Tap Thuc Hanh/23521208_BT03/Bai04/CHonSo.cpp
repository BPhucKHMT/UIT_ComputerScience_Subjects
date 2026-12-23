#include "CHonSo.h"

istream& operator >> (istream& in, CHonSo& x) {
	cout << "Nhap phan nguyen:";
	in >> x.Nguyen;
	cout << "Nhap Tu:";
	in >> x.Tu;
	cout << "Nhap Mau:";
	in >> x.Mau;
	return in;

}

ostream& operator << (ostream& out, CHonSo x)
{
	out << x.Nguyen << "(" << x.Tu << "/" << x.Mau << ")";
	return out;
}
