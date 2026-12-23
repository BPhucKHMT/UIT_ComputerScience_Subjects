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
	CDuongTron();
	CDuongTron(float, float, float);
	CDuongTron(const CDuongTron&);
	CDuongTron& operator= ( const CDuongTron&);
	friend ostream& operator << (ostream& out, CDuongTron);
};

