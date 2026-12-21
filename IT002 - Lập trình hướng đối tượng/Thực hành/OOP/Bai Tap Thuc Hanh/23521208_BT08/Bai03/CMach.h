#pragma once
#include "CMachDien.h"
#include "CMachNoiTiep.h"
#include "CMachSongSong.h"
class CMach
{
private:
	CMachDien *Mach;
public:
	void Nhap();
	void Xuat();
	float DienTroTuongDuong();
};

