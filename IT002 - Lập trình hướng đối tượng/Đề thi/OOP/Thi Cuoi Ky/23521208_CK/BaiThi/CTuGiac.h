#include <iostream>
#pragma once
using namespace std;

class CTuGiac
{
protected:
	float a; // Do dai canh
public:
	virtual void Nhap();
	virtual void Xuat();
	virtual float ChuVi() = 0;
	virtual float DienTich() = 0;
};

