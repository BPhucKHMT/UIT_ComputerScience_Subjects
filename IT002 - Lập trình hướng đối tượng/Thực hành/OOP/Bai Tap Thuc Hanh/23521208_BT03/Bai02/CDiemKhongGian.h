#include <iostream>
#pragma once
using namespace std;

class CDiemKhongGian
{
private:
	float x;
	float y;
	float z;

public:
	friend istream& operator >> (istream& in, CDiemKhongGian&);
	friend ostream& operator << (ostream& out, CDiemKhongGian);
};

