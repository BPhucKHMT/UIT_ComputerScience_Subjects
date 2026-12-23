#include <iostream>
#pragma once
using namespace std;

class CSoPhuc
{
private:
	float thuc;
	float ao;
public:
	CSoPhuc();
	CSoPhuc(float, float);
	CSoPhuc(const CSoPhuc&);
	friend ostream& operator << (ostream& out, CSoPhuc);
	CSoPhuc& operator = (const CSoPhuc&);
};

