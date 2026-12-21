#pragma once
#include <iostream>
using namespace std;

typedef class PhanSo PHANSO;
class PhanSo
{
private:
	int tu;
	int mau;
public:
	void Nhap();
	void Xuat();
	void RutGon();
	PHANSO operator+ ( PHANSO);
	PHANSO operator- ( PHANSO);
	PHANSO operator* ( PHANSO);
	friend PHANSO operator/ ( PHANSO , PHANSO);
	friend PHANSO operator/ ( int , PHANSO);
	friend istream&  operator >>(istream& in, PHANSO&);
	friend ostream& operator << (ostream& out, PHANSO&);
};

