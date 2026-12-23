#include "CMangDong.h"

istream& operator >> (istream& in, CMangDong& b)
{
	cout << "Nhap gia  tri n ";
	cin >> b.n;
	b.a = new int[b.n];
	for (int i = 0; i < b.n; i++)
	{
		in >> b.a[i];
	}
	return in;
}

ostream& operator << (ostream& out, CMangDong b)
{
	for (int i = 0; i < b.n; i++)
	{
		out << b.a[i] << " ";
	}
	return out;
}