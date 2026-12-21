#pragma once
#include "CSach.h"

class CSachGiaoKhoa:public CSach
{
private:
	int TinhTrang;
public:
	void Nhap();
	void Xuat();
	float ThanhTien();
	string GetTen()
	{
		return NXB;
	}
};

