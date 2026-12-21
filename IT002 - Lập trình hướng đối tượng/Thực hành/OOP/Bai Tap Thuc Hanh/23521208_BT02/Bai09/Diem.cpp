#include <iostream>
#include "Diem.h"
using namespace std;

void Diem::Nhap()
{
	cout << "Nhap toa do x ";
	cin >> x;
	cout << "Nhap toa do y";
	cin >> y;
}

void Diem::Xuat()
{
	cout << "(" << x << ", " << y << ")\n";
}

