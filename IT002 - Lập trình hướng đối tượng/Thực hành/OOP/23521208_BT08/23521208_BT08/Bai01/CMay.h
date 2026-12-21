#include "CChiTiet.h"
#pragma once

class CMay
{
private:
	int n;
	CChiTiet* arr[100];
public:
	void Nhap();
	void Xuat();
	float TriGia();
	CChiTiet* TimKiem(string);
	int SoLuongChiTietDon();
};

