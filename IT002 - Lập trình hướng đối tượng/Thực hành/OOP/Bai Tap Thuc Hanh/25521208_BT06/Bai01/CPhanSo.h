#pragma once
#include <iostream>
using namespace std;

class CPhanSo
{
private:
	int tu;
	int mau;
public:
	CPhanSo();
	CPhanSo(int, int);
	CPhanSo(const CPhanSo&);
	void RutGon();
	friend CPhanSo operator+ (CPhanSo, CPhanSo);
	friend CPhanSo operator- (CPhanSo, CPhanSo);
	friend CPhanSo operator* (CPhanSo, CPhanSo);
	friend CPhanSo operator/ (CPhanSo, CPhanSo);

	friend istream& operator >>(istream& in, CPhanSo&);
	friend ostream& operator << (ostream& out, CPhanSo&);

	CPhanSo& operator+= (const CPhanSo&);
	CPhanSo& operator-= (const CPhanSo&);
	CPhanSo& operator*= (const CPhanSo&);
	CPhanSo& operator /= (const CPhanSo&);

	CPhanSo& operator++();
	CPhanSo operator++(int);

};

