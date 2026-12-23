#include "CMachNoiTiep.h"
#include "CDienTro.h"

void CMachNoiTiep::Nhap()
{
	cout << "Nhap so luong thanh phan cua mach noi tiep :";
	cin >> n;
	for (int i = 0; i < n; i++)
	{
		int loai;
		cout << "Nhap loai (0. Noi tiep, 1. Song song , 2.Dien Tro):";
		cin >> loai;
		switch (loai)
		{
		case 0: ds[i] = new CMachNoiTiep;
			break;
		case 1: ds[i] = new CMachSongSong;
			break;
		case 2: ds[i] = new CDienTro;
			break;
		}
		ds[i]->Nhap();
	}
}

void CMachNoiTiep::Xuat()
{
	cout << "So mach dien thanh phan cua mach noi tiep: " << n<< endl;
	for (int i = 0; i < n; i++)
	{
		ds[i]->Xuat();
		
	}
}

float CMachNoiTiep::TinhDienTro()
{
	float sum = 0;
	for (int i = 0; i < n; i++)
	{
		sum += ds[i]->TinhDienTro();
	}
	return sum;
}