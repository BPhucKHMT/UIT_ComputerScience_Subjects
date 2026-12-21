#pragma once
#include "CNhanVien.h"

class CQuanLy:public CNhanVien
{
private:
	float HeSoChucVu;
	float Thuong;
public:
	void Nhap();
	void Xuat();
	float Luong();
	CNhanVien* TimNhanVien(string );
};

