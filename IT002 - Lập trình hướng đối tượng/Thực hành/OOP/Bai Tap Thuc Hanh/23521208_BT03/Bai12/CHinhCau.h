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
	friend istream& operator >> (istream& in, CHinhCau&);
	friend ostream& operator << (ostream& out, CHinhCau);

};

