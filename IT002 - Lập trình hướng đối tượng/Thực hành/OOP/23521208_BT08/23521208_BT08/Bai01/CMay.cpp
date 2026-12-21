#include "CMay.h"
#include "CChiTietDon.h"
#include "CChiTietPhuc.h"

void CMay::Nhap()
{
	
	cout << "Nhap so chi tiet thanh phan cua may ";
	cin >> n;
	int loai;
	for (int i = 0; i < n; i++)
	{
		cout << "Nhap chi tiet con thu " << i + 1 << " cua may:" << endl;
		cout << "Nhap loai chi tiet (0.Chi tiet don , 1.Chi tiet phuc)";
		cin >> loai;
		if (loai == 0)
			arr[i] = new CChiTietDon;
		else if (loai == 1)
			arr[i] = new CChiTietPhuc;
		arr[i]->Nhap();
	}
}

void CMay::Xuat()
{
	cout << "Danh sach cac chi tiet thanh phan cua may ";
		for (int i = 0; i < n; i++)
		{
			arr[i]->Xuat();
		}
}

float CMay::TriGia()
{
	
	float Tong = 0;
	for (int i = 0; i < n; i++)
	{
		Tong += arr[i]->TriGia();
	}
	return Tong;
}

CChiTiet* CMay::TimKiem(string ms)
{
	for (int i = 0; i < n; i++)
	{
		CChiTiet* kq = arr[i]->TimKiem(ms);
		if (kq != NULL)
			return kq;
	}
	return NULL;
}

int CMay::SoLuongChiTietDon()
{
	int Dem = 0;
	for (int i = 0; i < n; i++)
	{
		Dem += arr[i]->SoLuongChiTietDon();
	}
	return Dem;
}