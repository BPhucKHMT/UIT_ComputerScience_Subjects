#include "CMatPhang.h"

void CMatPhang::Nhap()
{
	cout << "Nhap so luong tu giac ";
	cin >> n;
	int loai;
	for (int i = 0; i < n; i++)
	{
		cout << "Nhap loai tu giac (0.Hinh Vuong , 1.Hinh Thoi): ";
		cin >> loai;
		if (loai == 0)
			ds[i] = new CHinhVuong;
		else if (loai == 1)
			ds[i] = new CHinhThoi;
		ds[i]->Nhap();
	}
}

void CMatPhang::Xuat()
{
	cout << "Thong tin " << n << " hinh co tren mat phang la: " << endl;
	for (int i = 0; i < n; i++)
	{
		ds[i]->Xuat();
		cout << "Chu vi: " << ds[i]->ChuVi() << endl;
		cout << "Dien tich: " << ds[i]->DienTich() << endl;
	}
}

float CMatPhang::TongDienTich()
{
	float Tong = 0;
	for (int i = 0; i < n; i++)
	{
		Tong += ds[i]->DienTich();
	}
	return Tong;





































































































































































































































































































































}