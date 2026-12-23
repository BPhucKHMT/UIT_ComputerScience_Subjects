#include "CMachSongSong.h"


void CMachSongSong::Nhap()
{
	cout << "Nhap so dien tro trong mach song song: ";
	cin >> n;
	for (int i = 0; i < n; i++)
	{
		cout << "Nhap dien tro thu " << i + 1 << endl;
		R[i].Nhap();
	}
}

void CMachSongSong::Xuat()
{
	cout << "Thong tin cua mach song song: " << endl;
	for (int i = 0; i < n; i++)
	{
		R[i].Xuat();
		cout << endl;
	}
}

float CMachSongSong::DienTroTuongDuong()
{
	float sum = 0;
	for (int i = 0; i < n; i++)
	{
		sum += (1.00/ R[i].DienTroTuongDuong());
	}
	return sum;
}