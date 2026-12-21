#include <iostream>
#pragma once
using namespace std;
class CHonSo
{
private:
	int Nguyen;
	int Tu;
	int Mau;
public:
	friend istream& operator >> (istream& in, CHonSo&);
	friend ostream& operator << (ostream& out, CHonSo);
};

