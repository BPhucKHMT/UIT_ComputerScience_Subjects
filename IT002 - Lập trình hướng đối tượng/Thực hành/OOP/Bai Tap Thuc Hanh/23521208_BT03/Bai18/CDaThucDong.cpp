#include "CDaThucDong.h"

istream& operator >> (istream& in, CDaThucDong& b)
{
	cout << "Nhap gia  tri n ";
	cin >> b.n;
	b.a = new int[b.n];
	for (int i = b.n; i >= 0; i--)
	{
		cout << "Nhap a[" << i << "]: ";
		in >> b.a[i];
	}
	return in;
}

ostream& operator << (ostream& out, CDaThucDong b)
{
	for (int i = b.n; i >= 1; i--)
	{
		cout << setw(3) << "(" << b.a[i] << ")";
		cout << "x^" << i << " + ";
	}
	cout << setw(3) << "(" << b.a[0] << ") ";
	return out;
}