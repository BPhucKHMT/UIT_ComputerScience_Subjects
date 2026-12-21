#include <iostream>
#include <cmath>
#include <iomanip>
#include "Ngay.h"
using namespace std;

int main()
{
	NGAY x;
	x.Nhap();
	NGAY temp = x.NgayKeTiep();
	cout << "Ngay ke tiep  la ngay ";
	temp.Xuat();
	return 0;

}
