#include <iostream>
#include <cmath>
#include <iomanip>
#include "SoPhuc.h"
using namespace std;

int main()
{
	SOPHUC z1, z2;
	cout << "Nhap so phuc thu 1 \n";
	z1.Nhap();
	cout << "Nhap so phuc thu 2 \n";
	z2.Nhap();
	SOPHUC temp;

	cout << "Tong la  " << endl;
	temp = z1 + z2;
	temp.Xuat();
	cout << endl;

	cout << "Hieu la " << endl;
	temp = z1 - z2;
	temp.Xuat();
	cout << endl;

	cout << "Tich la " << endl;
	temp = z1 * z2;
	temp.Xuat();
	cout << endl;

	cout << "Thuong la " << endl;
	temp = z1 / z2;
	temp.Xuat();
	cout << endl;

	return 0;
}
