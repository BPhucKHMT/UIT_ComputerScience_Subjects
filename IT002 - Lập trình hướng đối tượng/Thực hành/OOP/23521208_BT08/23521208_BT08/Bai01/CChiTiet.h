#include <iostream>
#include <string>
#pragma once
#include <string>
using namespace std;
class CChiTiet
{
protected:
	string MaSo;
public:
	virtual void Nhap();
	virtual void Xuat();
	virtual float TriGia();
	virtual CChiTiet* TimKiem(string);
	virtual int SoLuongChiTietDon();
};

