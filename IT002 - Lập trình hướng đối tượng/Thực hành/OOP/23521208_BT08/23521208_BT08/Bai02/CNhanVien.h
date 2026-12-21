#include <iostream>
#include <string>
#include <iomanip>
#pragma once
using namespace std;

class CNhanVien
{
protected:
	string HoTen;
	string NgaySinh;
	float LuongCoBan;
public:
	virtual void Nhap();
	virtual void Xuat();
	virtual float Luong();
	virtual CNhanVien* TimNhanVien(string );
};

