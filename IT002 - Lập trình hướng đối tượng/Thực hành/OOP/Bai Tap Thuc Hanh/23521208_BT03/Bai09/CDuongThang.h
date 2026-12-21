#include <iostream>
#pragma once
using namespace std;

class CDuongThang
{
private:
	float a;
	float b;
	float c;
public:
	friend istream& operator >> (istream& in, CDuongThang& x);
	friend ostream& operator << (ostream& out, CDuongThang x);

};

