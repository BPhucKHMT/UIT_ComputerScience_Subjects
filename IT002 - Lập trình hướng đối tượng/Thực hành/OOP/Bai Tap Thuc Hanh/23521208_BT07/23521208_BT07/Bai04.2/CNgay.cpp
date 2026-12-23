#include "CNgay.h"

CNgay::CNgay()
{
	ngay = 1;
	thang = 1;
	nam = 1;
}

CNgay::CNgay(int D, int M, int Y)
{
	ngay = D;
	thang = M;
	nam = Y;
}

CNgay::CNgay(const CNgay& x)
{
	ngay = x.ngay;
	thang = x.thang;
	nam = x.nam;
}

istream& operator >> (istream& in, CNgay& x)
{
	cout << "Nhap ngay";
	in >> x.ngay;
	cout << "Nhap thang";
	in >> x.thang;
	cout << "Nhap nam";
	in >> x.nam;
	return in;
}

ostream& operator << (ostream& out, CNgay x)
{
	out << x.ngay << "/" << x.thang << "/" << x.nam << "\n";
	return out;
}

bool CNgay::operator==(const CNgay& x) 
{
	return (ngay == x.ngay && thang == x.thang && nam == x.nam);
}

bool CNgay::operator!=(const CNgay& x) 
{
	return !(*this == x);
}