#include <iostream>
#include <string>
#pragma once
using namespace std;

class CDienTro
{
protected:
	string MaSoThietBi;
	float GiaTriDienTro;
public:
	 void Nhap();
	 void Xuat();
	 float DienTroTuongDuong();
};

