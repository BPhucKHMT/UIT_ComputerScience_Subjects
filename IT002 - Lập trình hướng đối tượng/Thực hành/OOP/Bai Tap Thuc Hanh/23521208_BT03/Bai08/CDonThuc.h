#include <iostream>
#pragma once
using namespace std;

class CDonThuc
{
private:
	float a;
	int n;
public:
	friend istream& operator >> (istream& in, CDonThuc& x);
	friend ostream& operator << (ostream& out, CDonThuc x);

};

