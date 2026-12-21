#include <iostream>
#pragma once
using namespace std;

class CMangDong {
private:
	int n;
	int *a;
public:
	friend istream& operator >> (istream& in, CMangDong&);
	friend ostream& operator << (ostream& out, CMangDong);
};

