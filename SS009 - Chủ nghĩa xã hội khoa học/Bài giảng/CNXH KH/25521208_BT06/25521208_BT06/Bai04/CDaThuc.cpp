#include "CDaThuc.h"

istream& operator >> (istream& in, CDaThuc& F)
{
	cout <<"Nhap so bac cua da thuc: ";
	in >> F.n;
	for (int i = F.n; i >= 0; i--)
	{
		cout << "Nhap a[" << i << "] ";
		in >> F.a[i];
	}
	return in;
}

ostream& operator << (ostream& out, CDaThuc F)
{
	for (int i = F.n; i >= 1; i--)
	{
		out << F.a[i] << "x^" << i ;
		if(F.a[i-1]>=0) 
			out << "+";
	}
	out << F.a[0];
	return out;

}

int MaxNum(int a, int b)
{
	if (a >= b)
		return a;
	return b;
}

void CDaThuc::RutGon()
{
	while(a[n] == 0 && n > 0)
		n--;
}

CDaThuc CDaThuc::operator+(CDaThuc& F)
{
	CDaThuc temp;
	temp.n = MaxNum(n, F.n);
	for (int i = 0; i  <=temp.n; i++)
		temp.a[i] = 0;
	for(int i = 0; i <= n; i++)
		temp.a[i] += a[i];
	for (int i =0 ; i <= F.n; i++)
		temp.a[i] += F.a[i];
	temp.RutGon();
	return temp;
}

CDaThuc CDaThuc::operator-(CDaThuc& F)
{
	CDaThuc temp;
	temp.n = MaxNum(n, F.n);
	for (int i = 0; i <= temp.n; i++)
		temp.a[i] = 0;
	for (int i = 0; i <= n; i++)
		temp.a[i] += a[i];
	for (int i = 0; i <= F.n; i++)
		temp.a[i] -= F.a[i];
	temp.RutGon();
	return temp;
}

CDaThuc CDaThuc::operator*(CDaThuc& F)
{
	CDaThuc temp;
	temp.n = n + F.n;
	for (int i = 0; i <= temp.n; i++)
		temp.a[i] = 0;
	for (int i = 0; i <= F.n; i++)
		for(int j =0 ; j <= n; j++)
			temp.a[i+j] += F.a[i]* a[j];
	temp.RutGon();
	return temp;
}

CDaThuc CDaThuc::operator/(CDaThuc& F)
{
	CDaThuc temp;
	temp.n = MaxNum(n - F.n, 0);
	for (int i = 0; i <= temp.n; i++)
		temp.a[i] = 0;
	CDaThuc BC = *this;
	CDaThuc C = F;
	while (BC.n >= C.n)
	{
		CDaThuc TG;
		TG.n = BC.n - C.n;
		for (int i = 0; i <= TG.n; i++)
			TG.a[i] = 0;
		TG.a[TG.n] = BC.a[BC.n] / C.a[C.n];
		temp = temp + TG;

		CDaThuc Tru = TG * C;
		BC = BC - Tru;
	}
	temp.RutGon();
	return temp;
}

CDaThuc& CDaThuc::operator+=(CDaThuc& F)
{
	CDaThuc temp;
	temp.n = MaxNum(n, F.n);
	for (int i = 0; i <= temp.n; i++)
		temp.a[i] = 0;
	for (int i = 0; i <= n; i++)
		temp.a[i] += a[i];
	for (int i = 0; i <= F.n; i++)
		temp.a[i] += F.a[i];
	temp.RutGon();
	*this = temp;
	return *this;
}

CDaThuc& CDaThuc::operator-=(CDaThuc& F)
{
	CDaThuc temp;
	temp.n = MaxNum(n, F.n);
	for (int i = 0; i <= temp.n; i++)
		temp.a[i] = 0;
	for (int i = 0; i <= n; i++)
		temp.a[i] += a[i];
	for (int i = 0; i <= F.n; i++)
		temp.a[i] -= F.a[i];
	temp.RutGon();
	*this = temp;
	return *this;
}

CDaThuc& CDaThuc::operator*=(CDaThuc& F)
{
	CDaThuc temp;
	temp.n = n + F.n;
	for (int i = 0; i <= temp.n; i++)
		temp.a[i] = 0;
	for (int i = 0; i <= F.n; i++)
		for (int j = 0; j <= n; j++)
			temp.a[i + j] += F.a[i] * a[j];
	temp.RutGon();
	*this = temp;
	return *this;
}

CDaThuc& CDaThuc::operator/=(CDaThuc& F)
{
	CDaThuc temp;
	temp.n = MaxNum(n - F.n, 0);
	for (int i = 0; i <= temp.n; i++)
		temp.a[i] = 0;
	CDaThuc BC = *this;
	CDaThuc C = F;
	while (BC.n >= C.n)
	{
		CDaThuc TG;
		TG.n = BC.n - C.n;
		for (int i = 0; i <= TG.n; i++)
			TG.a[i] = 0;
		TG.a[TG.n] = BC.a[BC.n] / C.a[C.n];
		temp = temp + TG;

		CDaThuc Tru = TG * C;
		BC = BC - Tru;
	}
	temp.RutGon();
	*this = temp;
	return *this;
}