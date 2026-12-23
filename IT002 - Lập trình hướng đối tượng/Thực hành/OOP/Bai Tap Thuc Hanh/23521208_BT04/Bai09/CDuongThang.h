#include <iostream>
#pragma once
using namespace std;

class CDuongThang // y=ax+b
{
private:
	float a;
	float b;
public:
	CDuongThang();
	CDuongThang(float, float);
	CDuongThang(const CDuongThang&);
	~CDuongThang();
};

