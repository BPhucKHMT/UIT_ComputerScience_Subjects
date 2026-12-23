#include <iostream>
#include <string>
#include "CNguoi.h"
#include "CDate.h"
#pragma once
using namespace std;

class CSoHong
{
protected:
	string SoGiayChungNhan;
	CNguoi Nguoi;
	int SoThuaDat;
	int SoBanDo;
	string DiaChiDat;
	CDate NgayCap;
	float DienTich;
	float DonGiaThue;
public:
	virtual void Nhap();
	virtual void Xuat();


};

