#pragma once
#include "CNhanVien.h"
#include "CVanPhong.h"
#include "CQuanLy.h"
#include "CSanXuat.h"
class CCongTy
{
private:
	int n;
	CNhanVien* ds[100];
public:
	void Nhap();
	void Xuat();
	float Luong();
	CNhanVien* TimNhanVien(string hoten);
};

