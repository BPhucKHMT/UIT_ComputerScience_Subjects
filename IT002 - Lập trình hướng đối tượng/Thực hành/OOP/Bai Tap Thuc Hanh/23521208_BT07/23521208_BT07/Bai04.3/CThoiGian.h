#include <iostream>
#include <iomanip>
#pragma once
using namespace std;

class CThoiGian
{
private:
	int Gio;
	int Phut;
	int Giay;
public:
	CThoiGian();
	CThoiGian(int, int, int);
	CThoiGian(const CThoiGian&);

	friend istream& operator >> (istream& in, CThoiGian& x);
	friend ostream& operator << (ostream& out, CThoiGian x);

	bool operator==(const CThoiGian&);
	bool operator!=(const CThoiGian&);
};

