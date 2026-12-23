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
	CHonSo();
	CHonSo(int, int, int);
	CHonSo(const CHonSo&);
	friend ostream& operator << (ostream& out, CHonSo);
	CHonSo& operator= (const CHonSo&);
};

