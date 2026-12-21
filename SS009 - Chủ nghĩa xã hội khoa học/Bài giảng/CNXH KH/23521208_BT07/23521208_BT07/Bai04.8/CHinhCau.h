#include <iostream>
#pragma once
#include "CDiemKhongGian.h"
using namespace std;

class CHinhCau
{
private:
	CDiemKhongGian I;
	float r;
public:
	CHinhCau();
	CHinhCau(float, float, float, float);
	CHinhCau(const CHinhCau&);

	friend istream& operator >> (istream& in, CHinhCau&);
	friend ostream& operator << (ostream& out, CHinhCau);

	bool operator==(const CHinhCau&);
	bool operator!=(const CHinhCau&);
};

