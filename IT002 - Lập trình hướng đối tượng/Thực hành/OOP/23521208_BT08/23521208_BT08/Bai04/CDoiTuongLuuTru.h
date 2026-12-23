#include <iostream>
#include <string>
#pragma once
using namespace std;

class CDoiTuongLuuTru
{
protected:
	string Ten;
	string NgayThangTaoLap;
	float DungLuong;
public:
	virtual void Nhap();
	virtual void Xuat();
	virtual float TongDungLuong();
	virtual int DemTapTin();
	virtual int DemThuMuc();
};

