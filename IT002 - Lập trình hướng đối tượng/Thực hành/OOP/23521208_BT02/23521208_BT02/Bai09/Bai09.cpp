#include <iostream>
#include <cmath>
#include <iomanip>
#include "Diem.h"
#include "DuongTron.h"
using namespace std;

int main()
{
	DUONGTRON c;
	c.Nhap();
	c.Xuat();
	cout << "\nChu vi la " << c.ChuVi();
	cout << "\nDien tich la " << c.DienTich() << endl;
	return 0;
}