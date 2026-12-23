#pragma once
#include "CDienTro.h"

class CMachDien : public CDienTro
{	
protected:
	int n;
	CDienTro R[100];
public:
	virtual void Nhap();
	virtual void Xuat();
	virtual float DienTroTuongDuong();

};

