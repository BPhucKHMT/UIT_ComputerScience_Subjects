#include <iostream>
#include <iomanip>
#pragma once
using namespace std;

class CDaThucDong {
private:
	int n;
	int *a;
public:
	friend istream& operator >> (istream& in, CDaThucDong&);
	friend ostream& operator << (ostream& out, CDaThucDong);
};

