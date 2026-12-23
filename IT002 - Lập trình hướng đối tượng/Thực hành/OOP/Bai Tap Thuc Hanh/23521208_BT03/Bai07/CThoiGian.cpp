#include "CThoiGian.h"
#include <iomanip>

istream& operator >> (istream& in, CThoiGian& x)
{
	cout << "Nhap gio : ";
	in >> x.Gio;
	cout << "Nhap phut : ";
	in >> x.Phut;
	cout << "Nhap giay : ";
	in >> x.Giay;
	return in;
}

ostream& operator << (ostream& out, CThoiGian x)
{
	out << setw(6);
	out << "\nGio = " << x.Gio;
	out << "\nPhut = " << x.Phut;
	out << "\nGiay = " << x.Giay;
	return out;
}
