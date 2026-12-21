#include <iostream>
#include "DiemKhongGian.h"
using namespace std;

void DiemKhongGian::Nhap()
{
	cout << "Nhap x ";
	cin >> this->x;
	cout << "Nhap y ";
	cin >> this->y;
	cout << "Nhap z ";
	cin >> this->z;
}


void DiemKhongGian::Xuat()
{
	cout << "\n x = " << this->x;
	cout << "\n y = " << this->y;
	cout << "\n z = " << this->z;
}


float DiemKhongGian::KhoangCach(DiemKhongGian q)
{
	return sqrt((q.x - this->x) * (q.x - this->x) + (q.y - this->y) * (q.y - this->y) + (q.z - this->z) * (q.z - this->z));
}