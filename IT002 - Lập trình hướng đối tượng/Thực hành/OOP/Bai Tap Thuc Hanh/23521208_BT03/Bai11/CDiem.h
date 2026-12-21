#include <iostream>
#pragma once
using namespace std;
class CDiem
{
private:
	float x;
	float y;
public:
	friend istream& operator >> (istream& in, CDiem&);
	friend ostream& operator << (ostream& out, CDiem);
};

