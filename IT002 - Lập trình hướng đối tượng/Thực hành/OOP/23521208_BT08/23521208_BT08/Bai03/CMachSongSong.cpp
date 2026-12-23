#include "CMachSongSong.h"


void CMachSongSong::Nhap()
{
	cout << "Nhap so luong thanh phan cua mach song song :";
	cin >> n;
	for (int i = 0; i < n; i++)
	{
		int loai;
		cout << "Nhap loai (0. Noi tiep, 1. Song song, 2.Dien Tro ):";
		cin >> loai;
		switch (loai)
		{
		case 0:
			ds[i] = new CMachNoiTiep;
			break;
		case 1:
			ds[i] = new CMachSongSong;
			break;
		case 2: ds[i] = new CDienTro;
		}
		ds[i]->Nhap();
	}
}

void CMachSongSong::Xuat()
{
	cout << "So mach dien thanh phan cua mach song song " << ": " << n << endl;
	for (int i = 0; i < n; i++)
	{
		ds[i]->Xuat();
	
	}
}

float CMachSongSong::TinhDienTro()
{
	float sum = 0;
	for (int i = 0; i < n; i++)
	{
		sum += (1/ ds[i]->TinhDienTro());
	}
	return 1/sum;
}