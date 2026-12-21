#include <iostream>
#include <cmath>
#include <iomanip>
#include "PhanSo.h"
using namespace std;

int main()
{
	PhanSo ps;
	ps.Nhap();
	int kq = ps.KiemTra();
	ps.Xuat();
	switch (kq)
	{
	case 1: cout << "\nPhan so > 0 ";
		break;
	case -1: cout << "\nPhan so < 0";
		break;
	case 0: cout << "\nPhan so = 0";
		break;
	}
	return 0;
}





