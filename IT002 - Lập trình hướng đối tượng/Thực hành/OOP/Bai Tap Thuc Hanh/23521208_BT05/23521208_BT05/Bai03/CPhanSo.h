#include <iostream>
#pragma once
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
	friend ostream& operator << (ostream& out, CPhanSo);
	CPhanSo& operator= (const CPhanSo&);
};

