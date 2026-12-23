#include "CChiTietPhuc.h"


void CChiTietPhuc::Nhap()
{
	CChiTiet::Nhap();
	cout << "Nhap so chi tiet con ";
	cin >> n;
	int loai;
	for (int i = 0; i < n; i++)
	{
		cout << "Nhap chi tiet con thu " << i + 1 << " cua chi tiet phuc :" << endl;
		cout << "Nhap loai chi tiet (0.Chi tiet don , 1.Chi tiet phuc): ";
		cin >> loai;
		if (loai == 0)
			arr[i] = new CChiTietDon;
		else if (loai == 1)
			arr[i] = new CChiTietPhuc;
		arr[i]->Nhap();
	}
}

void CChiTietPhuc::Xuat()
{
	CChiTiet::Xuat();
	cout << "Danh sach cac chi tiet con cua chi tiet phuc";
	for (int i = 0; i < n; i++)
	{
		arr[i]->Xuat();
	}
}

float CChiTietPhuc::TriGia()
{
	float Tong = 0;
	for (int i = 0; i < n; i++)
	{
		Tong += arr[i]->TriGia();
	}
	return Tong;
}

CChiTiet* CChiTietPhuc::TimKiem(string ms)
{
	if (MaSo.compare(ms) == 0)
		return this;
	for (int i = 0; i < n; i++)
	{
		CChiTiet* kq = arr[i]->TimKiem(ms);
		if (kq != NULL)
			return kq;
	}
	return NULL;
}

int CChiTietPhuc::SoLuongChiTietDon()
{
	int Dem = 0;
	for (int i = 0; i < n; i++)
	{
		Dem += arr[i]->SoLuongChiTietDon();
	}
	return Dem;
}