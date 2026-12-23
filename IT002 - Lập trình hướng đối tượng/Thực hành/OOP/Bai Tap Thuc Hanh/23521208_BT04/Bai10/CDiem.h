#include <iostream>
#pragma once
using namespace std;

class CDiem
{
private:
	float x;
	float y;
public:
	CDiem();
	CDiem(float, float);
	CDiem(const CDiem&);
	~CDiem();
	friend class CDuongTron;
};

