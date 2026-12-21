#include <iostream>
#pragma once
using namespace std;

class CMaTranTinh {
private:
	int  m, n;
	int a[100][100];
public:
	friend istream& operator >> (istream& in,CMaTranTinh&);
	friend ostream& operator << (ostream& out,CMaTranTinh);
};

