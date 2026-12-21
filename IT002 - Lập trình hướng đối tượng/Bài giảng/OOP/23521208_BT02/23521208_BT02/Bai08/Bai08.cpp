#include <iostream>
#include <cmath>
#include <iomanip>
#include "Diem.h"
#include "TamGiac.h"
using namespace std;

int main()
{
	TAMGIAC t;
	t.Nhap();
	t.Xuat();
	cout << "Chu vi la " << t.ChuVi() << endl;
	cout << "Dien tich la " << t.DienTich() << endl;
	cout << "Trong tam co toa do la " << endl;
	DIEM g = t.TrongTam();
	g.Xuat();
	return 0;
}