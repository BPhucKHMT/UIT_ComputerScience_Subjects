#include "CNgay.h"

istream& operator >> (istream& in, CNgay& x)
{
	cout << "Nhap ngay";
	in >> x.ngay;
	cout << "Nhap thang";
	in >> x.thang;
	cout << "Nhap nam";
	in >> x.nam;
	return in;
}

ostream& operator << (ostream& out, CNgay x)
{
	out << x.ngay << "/" << x.thang << "/" << x.nam << "\n";
	return out;
}