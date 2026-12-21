#include "CCuaHang.h"

void CCuaHang::Nhap()
{
	cout << "Nhap so luong hoa don ";
	cin>> n;
	cin.ignore();
	for (int i = 0; i < n; i++)
		HoaDon[i].Nhap();
}

void CCuaHang::Xuat()
{
	for (int i = 0; i< n; i++)
	{
		cout << "Thong tin hoa don thu " << i << " la: " << endl;
			HoaDon[i].Xuat();
	}
}

float CCuaHang::TinhTien()
{
	float sum = 0;
	for (int i = 0; i < n; i++)
	{
		sum += HoaDon[i].TinhTien();
	}
	return sum;
}

void CCuaHang::TimMax()
{
	map <string, float> mp;
	for (int i = 0; i < n; i++)
	{
		mp[HoaDon[i].GetTenKhach()] += HoaDon[i].TinhTien();
	}
	float max = 0;
	for (auto it = mp.begin(); it != mp.end(); it++)
	{
		if ((*it).second >= max)
			max = (*it).second;
	}
	cout << "Danh sach khach hang tieu nhieu nhat la " << endl;
	for (auto it = mp.begin(); it != mp.end(); it++)
	{
		if ((*it).second == max)
		{
			cout << (*it).first;
			cout << endl;
		}

	}
	
}
	