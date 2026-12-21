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
	cout << endl;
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

CSoPhuc CSoPhuc::operator+(CSoPhuc& x)
{
	CSoPhuc z;
	z.thuc = thuc + x.thuc;
	z.ao = ao + x.ao;
	return z;
}

CSoPhuc CSoPhuc::operator-(CSoPhuc& x)
{
	CSoPhuc z;
	z.thuc = thuc - x.thuc;
	z.ao = ao - x.ao;
	return z;
}


CSoPhuc CSoPhuc::operator*(CSoPhuc& x)
{
	CSoPhuc z;
	z.thuc = thuc * x.thuc - ao * x.ao;
	z.ao = thuc * x.ao + ao * x.thuc;
	return z;
}

CSoPhuc CSoPhuc::operator/(CSoPhuc& x)
{
	CSoPhuc z;
	z.thuc = (thuc * x.thuc + ao * x.ao) / (x.thuc * x.thuc + x.ao * x.ao);
	z.ao = (ao * x.thuc - thuc * x.ao) / (x.thuc * x.thuc + x.ao * x.ao);
	return z;
}

CSoPhuc& CSoPhuc::operator+=(const CSoPhuc& x)
{
	thuc += x.thuc;
	ao += x.ao;
	return *this;
}

CSoPhuc& CSoPhuc::operator-=(const CSoPhuc& x)
{
	thuc -= x.thuc;
	ao -= x.ao;
	return *this;
}

CSoPhuc& CSoPhuc::operator*=(const CSoPhuc& x)
{
	float t = thuc;
	thuc = thuc * x.thuc - ao * x.ao;
	ao = t * x.ao + ao * x.thuc;
	return *this;
}

CSoPhuc& CSoPhuc::operator/=(const CSoPhuc& x)
{
	float t = thuc;
	thuc = (thuc * x.thuc + ao * x.ao) / (x.thuc * x.thuc + x.ao * x.ao);
	ao = (ao * x.thuc - t * x.ao) / (x.thuc * x.thuc + x.ao * x.ao);
	return *this;
}

CSoPhuc& CSoPhuc::operator++()
{
	thuc++;
	return *this;
}

CSoPhuc CSoPhuc::operator++(int)
{
	CSoPhuc temp = *this;
	thuc++;
	return temp;
}

CSoPhuc& CSoPhuc::operator--()
{
	thuc--;
	return *this;
}

CSoPhuc CSoPhuc::operator--(int)
{
	CSoPhuc temp = *this;
	thuc--;
	return temp;
}