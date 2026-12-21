#pragma once
#include "CNhanVien.h"
class CSanXuat:public CNhanVien
{
private:
	int SoSanPham;
public:
	void Nhap();
	void Xuat();
	float Luong();
	CNhanVien* TimNhanVien(string );
};

