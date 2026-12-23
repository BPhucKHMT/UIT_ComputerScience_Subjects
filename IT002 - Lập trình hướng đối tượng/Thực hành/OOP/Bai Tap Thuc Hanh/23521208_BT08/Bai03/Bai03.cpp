#include <iostream>
#include "CMach.h"

using namespace std;

int main()
{
	CMach m;
	m.Nhap();
	cout << "\nDien tro tuong duong cua mach la: " << m.DienTroTuongDuong() << endl;
	m.Xuat();

	return 0;
}