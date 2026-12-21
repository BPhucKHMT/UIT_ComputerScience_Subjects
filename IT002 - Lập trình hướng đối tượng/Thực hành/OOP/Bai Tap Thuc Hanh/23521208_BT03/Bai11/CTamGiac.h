#pragma once
#include "CDiem.h"

class CTamGiac
{
private:
	CDiem a;
	CDiem b;
	CDiem c;
public:
	friend istream& operator >> (istream& in, CTamGiac&);
	friend ostream& operator << (ostream& out, CTamGiac);

};

