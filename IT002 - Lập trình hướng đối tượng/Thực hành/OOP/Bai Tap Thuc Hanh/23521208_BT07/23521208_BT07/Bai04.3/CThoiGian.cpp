#include "CThoiGian.h"
#include <string>
CThoiGian::CThoiGian()
{
	Gio = 0;
	Phut = 0;
	Giay = 0;
}

CThoiGian::CThoiGian(int H, int M, int S)
{
	Gio = H;
	Phut = M;
	Giay = S;
}

CThoiGian::CThoiGian(const CThoiGian& x)
{
	Gio = x.Gio;
	Phut = x.Phut;
	Giay = x.Giay;
}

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
	out << string(2 - (to_string(x.Gio)).length(), '0') << x.Gio << ":" << string(2 - (to_string(x.Phut)).length(), '0') << x.Phut << ":" << string(2 - (to_string(x.Giay)).length(), '0') << x.Giay;
	out << endl;
	return out;
}

bool CThoiGian:: operator==(const CThoiGian& x) {
	return (Gio == x.Gio && Phut == x.Phut && Giay == x.Giay);
}

bool CThoiGian:: operator!=(const CThoiGian& x) {
	return !(*this == x);
}