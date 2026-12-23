#include "CChiTietDon.h"
#include "CChiTiet.h"
#pragma once
class CChiTietPhuc:public CChiTiet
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

