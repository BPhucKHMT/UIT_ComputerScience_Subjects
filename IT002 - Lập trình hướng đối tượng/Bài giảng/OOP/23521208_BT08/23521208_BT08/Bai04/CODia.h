#include "CDoiTuongLuuTru.h"
#include "CThuMuc.h"
#include "CTapTin.h"
#pragma once
class CODia
{
private:
	int n;
	CDoiTuongLuuTru* ds[100];
public:
	void Nhap();
	void Xuat();
	float TongDungLuong();
	int DemTapTin();
	int DemThuMuc();
};

