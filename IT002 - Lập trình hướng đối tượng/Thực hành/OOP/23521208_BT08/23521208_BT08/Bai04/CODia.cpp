#include "CODia.h"

void CODia::Nhap()
{

	cout << "Nhap so luong cac doi tuong luu tru cua o dia: ";
	cin >> n;
	cin.ignore();
	int loai;
	for (int i = 0; i < n; i++)
	{
		cout << "Nhap  doi tuong luu tru thu  " << i + 1 << " cua thu muc: " << endl;
		cout << "Nhap loai (0.Tap tin , 1.Thu muc ): ";
		cin >> loai;
		cin.ignore();
		if (loai == 0)
			ds[i] = new CTapTin;
		else if (loai == 1)
			ds[i] = new CThuMuc;
		ds[i]->Nhap();
	}
}


void CODia::Xuat()
{
	cout << "Danh sach cac doi tuong duoc luu tru cua o dia: " << endl;
	for (int i = 0; i < n; i++)
	{
		ds[i]->Xuat();
	}
}

float CODia::TongDungLuong()
{
	float TongDungLuong = 0;
	for (int i = 0; i < n; i++)
	{
		TongDungLuong += ds[i]->TongDungLuong();
	}
	return TongDungLuong;
}

int CODia::DemTapTin()
{
	int Dem = 0;
	for (int i = 0; i < n; i++)
	{
		Dem += ds[i]->DemTapTin();
	}
	return Dem;
}

int CODia::DemThuMuc()
{
	int Dem = 1;
	for (int i = 0; i < n; i++)
		Dem += ds[i]->DemThuMuc();
	return Dem;
}