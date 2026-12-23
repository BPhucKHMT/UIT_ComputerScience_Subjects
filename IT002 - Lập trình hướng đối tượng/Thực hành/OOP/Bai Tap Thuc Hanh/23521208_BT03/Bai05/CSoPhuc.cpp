#include "CSoPhuc.h"
#include "CSoPhuc.h"

istream& operator >> (istream& in, CSoPhuc& x)
{
	cout << "Nhap thuc ";
	cin >> x.thuc;
	cout << "Nhap ao ";
	cin >> x.ao;
	return in;
}

ostream& operator << (ostream& out, CSoPhuc x)
{
	out << x.thuc << " + " << x.ao << "i\n";
	return out;
}