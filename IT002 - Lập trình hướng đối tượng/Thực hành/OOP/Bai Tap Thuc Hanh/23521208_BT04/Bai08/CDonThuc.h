#include <iostream>
#pragma once
using namespace std;

class CDonThuc
{
private:
	float a;
	int n;
public:
	CDonThuc();
	CDonThuc(float, int);
	CDonThuc(const CDonThuc&);
	~CDonThuc();
};

