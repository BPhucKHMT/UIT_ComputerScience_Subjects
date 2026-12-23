#include <iostream>
#include <string>
#pragma once
using namespace std;

class CSach
{
protected:
	string MaSach;
	string TenSach;
	string NXB;
	int SoLuong;
	float DonGia;
public:
	virtual void Nhap();
	virtual void Xuat();
	virtual float ThanhTien() = 0;
	virtual string GetTen() = 0;
};

