#pragma once
#include "CSach.h"

class CSachThamKhao:public CSach
{
private:
	float TienThue;
public:
	void Nhap();
	void Xuat();
	float ThanhTien();
	string GetTen()
	{
		return NXB;
	}
};

