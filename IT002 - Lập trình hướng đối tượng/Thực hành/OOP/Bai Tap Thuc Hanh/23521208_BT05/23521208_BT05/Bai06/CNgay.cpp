#include "CNgay.h"

CNgay::CNgay()
{
	ngay = 1;
	thang = 1;
	nam = 1;
}

CNgay::CNgay(int D , int M , int Y)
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

ostream& operator << (ostream& out, CNgay x)
{
	out << x.ngay << "/" << x.thang << "/" << x.nam << "\n";
	return out;
}

CNgay& CNgay::operator=(const CNgay& x)
{
	ngay = x.ngay;
	thang = x.thang;
	nam = x.nam;
	cout << "Phuong thuc gan thong tin tu doi tuong khac " << endl;
	return *this;
}