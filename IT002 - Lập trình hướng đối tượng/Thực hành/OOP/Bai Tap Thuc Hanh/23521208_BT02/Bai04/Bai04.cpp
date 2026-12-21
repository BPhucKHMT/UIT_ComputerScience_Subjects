#include <iostream>
#include <cmath>
#include <iomanip>
#include "PhanSo.h"
using namespace std;

int main()
{
	PHANSO ps1, ps2;
	cout << "Nhap phan so thu nhat: \n";
	ps1.Nhap();
	cout << "Nhap phan so thu hai: \n";
	ps2.Nhap();
	PHANSO temp;

	cout << "Tong la  " << endl;
	temp = ps1 + ps2;
	temp.Xuat();
	cout << endl;

	cout << "Hieu la " << endl;
	temp = ps1 - ps2;
	temp.Xuat();
	cout << endl;

	cout << "Tich la " << endl;
	temp = ps1 * ps2;
	temp.Xuat();
	cout << endl;

	cout << "Thuong la " << endl;
	temp = ps1 / ps2;
	temp.Xuat();
	cout << endl;


	temp = 1 / ps2;
	cout << temp;
	return 0;
}

