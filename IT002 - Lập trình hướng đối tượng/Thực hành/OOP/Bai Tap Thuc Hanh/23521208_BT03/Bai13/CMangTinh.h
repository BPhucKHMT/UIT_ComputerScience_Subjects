#include <iostream>
#pragma once
using namespace std;

class CMangTinh {
private:
	int n;
	int a[100000];
public:
	friend istream& operator >> (istream& in, CMangTinh&);
	friend ostream& operator << (ostream& out, CMangTinh);
};

