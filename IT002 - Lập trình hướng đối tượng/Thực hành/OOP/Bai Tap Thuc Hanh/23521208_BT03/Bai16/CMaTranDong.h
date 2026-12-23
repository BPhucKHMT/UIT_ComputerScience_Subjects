#include <iostream>
#pragma once
using namespace std;

class CMaTranDong {
private:
	int  m, n;
	int **a ;
public:
	friend istream& operator >> (istream& in, CMaTranDong&);
	friend ostream& operator << (ostream& out, CMaTranDong);
};

