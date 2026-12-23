#pragma once
#include "CTuGiac.h"

class CHinhThoi:public CTuGiac
{
private:
	float d1; // duong cheo thu 1
	float d2; // duong cheo thu 2
public:
	void Nhap();
	void Xuat();
	float ChuVi();
	float DienTich();
};

