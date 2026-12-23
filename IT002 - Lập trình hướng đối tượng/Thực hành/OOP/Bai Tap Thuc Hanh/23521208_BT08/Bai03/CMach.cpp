#include "CMach.h"


void CMach::Nhap()
{
	int loai;
	cout << "Nhap loai mach:: (0.Mach noi tiep , 1.Mach song song): ";
	cin >> loai;
	cin.ignore();
	if (loai == 0)
		Mach = new CMachNoiTiep;
	else if (loai ==1)
		Mach = new CMachSongSong;
	else
	{
		cout <<"Loai mach khong hop le";
		return;
	}
	Mach->Nhap();
}

void CMach::Xuat()
{
	Mach->Xuat();
}

float CMach::DienTroTuongDuong()
{
	return (Mach->DienTroTuongDuong());
}