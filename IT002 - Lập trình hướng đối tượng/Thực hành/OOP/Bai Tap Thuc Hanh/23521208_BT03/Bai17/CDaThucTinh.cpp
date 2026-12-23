#include "CDaThucTinh.h"

istream& operator >> (istream& in, CDaThucTinh& b)
{
	cout << "Nhap gia  tri n ";
	cin >> b.n;
	for (int i = b.n; i >=0 ; i--)
	{
		cout << "Nhap a[" << i << "]: ";
		in >> b.a[i];
	}
	return in;
}

ostream& operator << (ostream& out, CDaThucTinh b)
{
	for (int i = b.n; i >= 1; i--)
	{
		cout << setw(3) << "(" << b.a[i] << ")";
		cout << "x^" << i << " + ";
	}
	cout << setw(3) << "(" << b.a[0] << ") ";
	return out;
}