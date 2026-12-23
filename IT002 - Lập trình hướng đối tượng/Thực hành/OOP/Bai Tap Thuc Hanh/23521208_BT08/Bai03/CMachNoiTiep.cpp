#include "CMachNoiTiep.h"
#include "CDienTro.h"

void CMachNoiTiep::Nhap()
{
	cout << "Nhap so dien tro trong mach noi tiep: ";
	cin >> n;
	for (int i = 0; i < n; i++)
	{
		cout << "Nhap dien tro thu " << i + 1 << endl;
		R[i].Nhap();
	}
}

void CMachNoiTiep::Xuat()
{
	cout << "Thong tin cua mach noi tiep: " << endl;
	for (int i = 0; i < n; i++)
	{
		R[i].Xuat();
		cout << endl;
	}
}

float CMachNoiTiep::DienTroTuongDuong()
{
	float sum = 0;
	for (int i = 0; i < n; i++)
	{
		sum += R[i].DienTroTuongDuong();
	}
	return sum;
}