#include <iostream>
#include "Diem.h"
#include "TamGiac.h"
using namespace std;

void TamGiac::Nhap()
{
	cout << "Nhap diem a " << endl;
	a.Nhap();
	cout << "Nhap diem b" << endl;
	b.Nhap();
	cout << "Nhao diem c" << endl;
	c.Nhap();

}

void TamGiac::Xuat()
{
	cout << "Diem A: ";
	a.Xuat();
	cout << "Diem B: ";
	b.Xuat();
	cout << "Diem C: ";
	c.Xuat();
}

float TamGiac::ChuVi()
{
	float a = this->a.KhoangCach(this->b );
	float b = this->a.KhoangCach(this->c);
	float c = this->b.KhoangCach(this->c);
	return a + b + c;
}

float TamGiac::DienTich()
{
	float a = this->a.KhoangCach(this->b);
	float b = this->a.KhoangCach(this->c);
	float c = this->b.KhoangCach(this->c);
	float P = this->ChuVi() / 2; // nua chu vi
	return sqrt(P * (P - a) * (P - c) * (P - b));

}

DIEM TamGiac::TrongTam()
{
	DIEM g;
	g.setx((this->a.getx() + this->b.getx() + this->c.getx()) / 3);
	g.sety ((this->a.gety() + this->b.gety() + this->c.gety()) / 3);
	return g;
}