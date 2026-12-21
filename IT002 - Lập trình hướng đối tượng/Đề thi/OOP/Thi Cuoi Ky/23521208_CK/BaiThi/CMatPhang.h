#pragma once
#include "CHinhThoi.h"
#include "CHinhVuong.h"

class CMatPhang
{
private:
	int n;
	CTuGiac* ds[100];
public:
	void Nhap();
	void Xuat();
	float TongDienTich();
};

