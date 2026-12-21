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
	~CHonSo();
};

