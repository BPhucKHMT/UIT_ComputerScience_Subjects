#include "CHonSo.h"

CHonSo::CHonSo()
{
	Tu = 0;
	Mau = 1;
	Nguyen = 0;
}

CHonSo::CHonSo( int N,int  T, int M )
{
	Nguyen = N;
	Tu = T;
	Mau = M;
}

CHonSo::CHonSo(const CHonSo& x)
{
	Nguyen = x.Nguyen;
	Tu = x.Tu;
	Mau = x.Mau;
}

ostream& operator << (ostream& out, CHonSo x)
{
	out << x.Nguyen << "(" << x.Tu << "/" << x.Mau << ")";
	return out;
}

CHonSo& CHonSo::operator= (const CHonSo& x)
{
	Nguyen = x.Nguyen;
	Tu = x.Tu;
	Mau = x.Mau;
	cout << "Phuong thuc gan thong tin tu doi tuong khac " << endl;
	return *this;
}
