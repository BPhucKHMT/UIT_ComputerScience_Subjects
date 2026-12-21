#include <iostream>
#include <cmath>
#include <iomanip>
#include "DiemKhongGian.h"
using namespace std;

int main()
{
	DiemKhongGian p,q;
	p.Nhap();
	q.Nhap();
	p.Xuat();
	q.Xuat();
	cout << "\n Khoang cach la " << p.KhoangCach(q);
	return 0;
}

