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


ostream& operator << (ostream& out, CThoiGian x)
{
	out << string(2 - (to_string(x.Gio)).length(), '0') << x.Gio << ":" << string(2 - (to_string(x.Phut)).length(), '0') << x.Phut << ":" << string(2 - (to_string(x.Giay)).length(), '0') << x.Giay;
	return out;
}

CThoiGian& CThoiGian::operator=(const CThoiGian& x)
{
	Gio = x.Gio;
	Phut = x.Phut;
	Giay = x.Giay;
	cout<<"Phuong thuc gan thong tin tu doi tuong khac vao doi tuong hien tai"<<endl;
	return *this;
}
