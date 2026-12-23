#include <iostream>
#pragma once
using namespace std;

class CSoPhuc
{
private:
	float thuc;
	float ao;
public:
	friend istream& operator >> (istream& in, CSoPhuc&);
	friend ostream& operator << (ostream& out, CSoPhuc);
};

