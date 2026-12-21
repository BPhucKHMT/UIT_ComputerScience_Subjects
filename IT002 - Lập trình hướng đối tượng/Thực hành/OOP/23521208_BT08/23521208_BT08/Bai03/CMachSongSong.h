#pragma once
#include "CMachDien.h"
#include "CMachNoiTiep.h"
#include "CDienTro.h"

class CMachSongSong:public CMachDien
{
protected:
	int n;
	CMachDien* ds[100];
public:
	void Nhap();
	void Xuat();
	float TinhDienTro();
};

