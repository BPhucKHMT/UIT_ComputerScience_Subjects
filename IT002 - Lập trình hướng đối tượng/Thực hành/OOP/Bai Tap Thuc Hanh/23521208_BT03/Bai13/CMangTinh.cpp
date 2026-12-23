#include "CMangTinh.h"

istream& operator >> (istream& in, CMangTinh& b)
{
	cout << "Nhap gia  tri n ";
	cin >> b.n;
	for (int i = 0; i < b.n; i++)
	{
		in >> b.a[i];
	}
	return in;
}

ostream& operator << (ostream& out, CMangTinh b)
{
	for (int i = 0; i < b.n; i++)
	{
		out << b.a[i] << " ";
	}
	return out;
}