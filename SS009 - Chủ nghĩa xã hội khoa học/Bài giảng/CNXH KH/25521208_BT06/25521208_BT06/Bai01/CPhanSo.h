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

	CPhanSo operator+ ( CPhanSo&);
	CPhanSo operator- ( CPhanSo&);
	CPhanSo operator* (CPhanSo&);
	CPhanSo operator/ ( CPhanSo&);

	friend istream& operator >>(istream& in, CPhanSo&);
	friend ostream& operator << (ostream& out, const  CPhanSo&);

	CPhanSo operator+= (const CPhanSo&);
	CPhanSo& operator-= (const CPhanSo&);
	CPhanSo& operator*= (const CPhanSo&);
	CPhanSo& operator /= (const CPhanSo&);

	CPhanSo& operator++();
	CPhanSo operator++(int);
	CPhanSo& operator--();
	CPhanSo operator--(int);


};

