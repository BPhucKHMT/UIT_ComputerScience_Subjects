#include "CChiTiet.h"
#pragma once

class CChiTietDon : public CChiTiet
{
private:
	 float GiaTien;
public:
	void Nhap();
	void Xuat();
	float TriGia();
	CChiTiet* TimKiem(string);
	int SoLuongChiTietDon();
};

