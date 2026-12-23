#include <iostream>
#include "SoPhuc.h"
using namespace std;

void SoPhuc::Nhap()
{
	cout << "Nhap thuc ";
	cin >> thuc;
	cout << "Nhap ao ";
	cin >> ao;
}

void SoPhuc::Xuat()
{
	cout << thuc << " + " << ao << "i\n";
}

SOPHUC SoPhuc::operator+(SOPHUC z2)
{
	SOPHUC temp;
	temp.thuc = this->thuc + z2.thuc;
	temp.ao = this->ao + z2.ao;
	return temp;
}

SOPHUC SoPhuc::operator-(SOPHUC z2)
{
	SOPHUC temp;
	temp.thuc = this->thuc - z2.thuc;
	temp.ao = this->ao - z2.ao;
	return temp;
}

SOPHUC SoPhuc::operator*(SOPHUC z2)
{
	SOPHUC temp;
	temp.thuc = (this->thuc * z2.thuc - this->ao * z2.ao);
	temp.ao = (this->thuc * z2.ao + this->ao * z2.thuc);
	return temp;
}

SOPHUC SoPhuc::operator/( SOPHUC z2)
{
	SOPHUC temp;
	temp.thuc = (this->thuc * z2.thuc + this->ao * z2.ao) / (z2.thuc * z2.thuc + z2.ao * z2.ao);
	temp.ao = (this->ao * z2.thuc - this->thuc * z2.ao) / (z2.thuc * z2.thuc + z2.ao * z2.ao);
	return temp;
}