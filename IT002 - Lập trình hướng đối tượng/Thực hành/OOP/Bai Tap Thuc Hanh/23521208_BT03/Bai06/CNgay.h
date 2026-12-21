#include <iostream>
#pragma once
using namespace std;
class CNgay
{
private:
	int ngay;
	int thang;
	int nam;
public:
	friend istream& operator >> (istream& in, CNgay&);
	friend ostream& operator << (ostream& out, CNgay);
};

