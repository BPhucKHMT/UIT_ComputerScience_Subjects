#include <iostream>
#pragma once
using namespace std;

class CThoiGian
{
private:
	int Gio;
	int Phut;
	int Giay;
public:
	friend istream& operator >> (istream& in, CThoiGian& x);
	friend ostream& operator << (ostream& out, CThoiGian x);
};

