#include <iostream>
#pragma once
using namespace std;

class CPhanSo
{
private:
	int tu;
	int mau;
public:
	friend istream& operator >> (istream& in, CPhanSo&);
	friend ostream& operator << (ostream& out, CPhanSo);
};

