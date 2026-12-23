#pragma once
#include "CDiem.h"

class CTamGiac
{
private:
	CDiem a;
	CDiem b;
	CDiem c;
public:
	CTamGiac();
	CTamGiac(float, float, float, float, float, float);
	CTamGiac(const CTamGiac&);

	friend istream& operator >> (istream& in, CTamGiac&);
	friend ostream& operator << (ostream& out, CTamGiac);

	bool operator==(const CTamGiac&);
	bool operator!=(const CTamGiac&);
};

