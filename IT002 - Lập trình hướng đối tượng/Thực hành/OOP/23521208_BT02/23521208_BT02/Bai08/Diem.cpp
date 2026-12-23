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

float Diem::KhoangCach(DIEM q)
{
	return sqrt((q.x - this->x) * (q.x - this->x) + (q.y - this->y) * (q.y - this->y));
}

float Diem::getx()
{
	return this->x;
}

float Diem::gety()
{
	return this->y;
}

void Diem::setx( float x)
{
	this->x = x;
}

void Diem::sety(float y)
{
	this->y = y;
}