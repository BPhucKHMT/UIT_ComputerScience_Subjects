#include <iostream>
#pragma once
using namespace std;

class CDaThuc
{
private:
	int n;
	float a[100];
public:
	friend istream& operator >> (istream&, CDaThuc&);
	friend ostream& operator <<  (ostream& , CDaThuc );

	void RutGon();

	CDaThuc operator + (CDaThuc&);
	CDaThuc operator - (CDaThuc&);
	CDaThuc operator * (CDaThuc&);
	CDaThuc operator / (CDaThuc&);

	CDaThuc& operator += (CDaThuc&);
	CDaThuc& operator -= (CDaThuc&);
	CDaThuc& operator *= (CDaThuc&);
	CDaThuc& operator /= (CDaThuc&);
};

