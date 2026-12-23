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

ostream& operator << (ostream& out, CSoPhuc x)
{
	out << x.thuc << " + " << x.ao << "i\n";
	return out;
}

CSoPhuc& CSoPhuc::operator= (const CSoPhuc& x)
{
	thuc = x.thuc;
	ao = x.ao;
	cout << "Phuong thuc gan thong tin tu doi tuong khac " << endl;
	return *this;
}