#pragma once
#include"CMachDien.h"
#include "CDienTro.h"
#include "CMachSongSong.h"

class CMachNoiTiep: public CMachDien
{
protected:
	int n;
	CMachDien* ds[100];
public:
	void Nhap();
	void Xuat();
	float TinhDienTro();
};

