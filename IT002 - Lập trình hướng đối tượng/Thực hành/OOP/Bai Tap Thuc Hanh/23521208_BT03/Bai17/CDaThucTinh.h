#include <iostream>
#include <iomanip>
#pragma once
using namespace std;

class CDaThucTinh {
private:
	int n;
	int a[100000];
public:
	friend istream& operator >> (istream& in, CDaThucTinh&);
	friend ostream& operator << (ostream& out, CDaThucTinh);
};

