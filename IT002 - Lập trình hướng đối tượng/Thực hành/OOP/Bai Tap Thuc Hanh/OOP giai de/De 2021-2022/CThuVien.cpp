#include "CThuVien.h"

void CThuVien::Nhap()
{
	cout << "Nhap so luong loai sach ";
	cin >> n;
	int loai;
	for (int i = 0; i < n; i++)
	{
		cout << "Nhap loai sach (0.Sach Giao Khoa , 1.Sach tham khao) ";
		cin >> loai;
		cin.ignore();
		if (loai == 0)
			ds[i] = new CSachGiaoKhoa;
		else if (loai == 1)
			ds[i] = new CSachThamKhao;
		ds[i]->Nhap();
		
	}
}

void CThuVien::Xuat()
{
	for (int i = 0; i < n; i++)
		ds[i]->Xuat();
}

float CThuVien::TinhThanhTien()
{

	float Sum = 0;
	for (int i = 0; i < n; i++)
	{
		Sum += ds[i]->ThanhTien();
	}
	return Sum;
}

void CThuVien::SachCoThanhTienItNhat()
{
	map <CSach*, float> mp;
	for (int i = 0; i < n; i++)
	{
		mp[ds[i]] += ds[i]->ThanhTien();
	}
	float Min = ds[0]->ThanhTien();
	for (auto it = mp.begin(); it != mp.end(); it++)
	{
		if ((*it).second < Min)
			Min = (*it).second;
	}
	cout << "Nhung sach co thanh tien phai tra it nhat la " << endl;
	for (auto it = mp.begin(); it != mp.end(); it++)
	{
		if ((*it).second == Min)
			(*it).first->Xuat();
	}

}

void CThuVien::Search( string Ten)
{
	cout << "Cac sach co ten NXB tim duoc la " << endl;
	for (int i = 0; i < n; i++)
	{
		if (ds[i]->GetTen() == Ten)
			ds[i]->Xuat();
	}
}