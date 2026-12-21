#include <iostream>
#pragma once
using namespace std;

class CDiemKhongGian
{
private:
	float x;
	float y;
	float z;

public:
	CDiemKhongGian();
	CDiemKhongGian(float, float, float);
	CDiemKhongGian(const CDiemKhongGian&);
	friend ostream& operator << (ostream& out, CDiemKhongGian);
	CDiemKhongGian& operator= (const CDiemKhongGian&);
	friend class CHinhCau;

};

