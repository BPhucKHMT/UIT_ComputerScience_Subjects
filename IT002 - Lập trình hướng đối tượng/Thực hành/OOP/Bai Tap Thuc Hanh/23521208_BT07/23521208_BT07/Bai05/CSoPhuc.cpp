#include "CSoPhuc.h"

CSoPhuc::CSoPhuc()
{
	thuc = 0;
	ao = 0;
}

CSoPhuc::CSoPhuc(float  T, float A)
{
	thuc = T;
	ao = A;
}

CSoPhuc::CSoPhuc(const CSoPhuc& x)
{
	thuc = x.thuc;
	ao = x.ao;
}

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

double Modul(const CSoPhuc& x)
{
	return sqrt(x.thuc * x.thuc + x.ao * x.ao);
}

bool CSoPhuc::operator==(const CSoPhuc& x) const
{
    return Modul(*this) == Modul(x);
}

bool CSoPhuc::operator!=(const CSoPhuc& x) const
{
    return Modul(*this) != Modul(x);
}

bool CSoPhuc::operator<(const CSoPhuc& x) const
{
    return Modul(*this) < Modul(x);
}

bool CSoPhuc::operator<=(const CSoPhuc& x) const
{
    return Modul(*this) <= Modul(x);
}

bool CSoPhuc::operator>(const CSoPhuc& x) const
{
    return Modul(*this) > Modul(x);
}

bool CSoPhuc::operator>=(const CSoPhuc& x) const
{
    return Modul(*this) >= Modul(x);
}
