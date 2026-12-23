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

	friend istream& operator >> (istream& in, CDuongThang& x);
	friend ostream& operator << (ostream& out, CDuongThang x);

	bool operator==(const CDuongThang& );
	bool operator!=(const CDuongThang& );
};

