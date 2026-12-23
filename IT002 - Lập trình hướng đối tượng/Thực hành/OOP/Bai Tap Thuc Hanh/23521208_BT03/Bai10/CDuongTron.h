#include <iostream>
#pragma once
#include "CDiem.h"
using namespace std;

class CDuongTron
{
private:
	CDiem I;
	float r;
public:
	friend istream& operator >> (istream& in, CDuongTron&);
	friend ostream& operator << (ostream& out, CDuongTron);

};

