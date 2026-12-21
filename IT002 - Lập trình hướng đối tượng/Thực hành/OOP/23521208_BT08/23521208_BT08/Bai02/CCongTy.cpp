#include "CCongTy.h"


void CCongTy::Nhap()
{
	cout << "Nhap so luong nhan vien cong ty ";
	cin >> n;
	cin.ignore();
	int loai;
	for (int i = 0; i < n; i++)
	{
		cout << "Nhap thong tin nhan vien thu " << i + 1 << endl;
		cout << "Nhap loai nhan vien(0.NhanVienVanPhong , 1.NhanVienSanXuat, 2.NhanVienQuanLy): ";
		cin >> loai;
		cin.ignore();
		if (loai == 0)
			ds[i] = new CVanPhong;
		else if (loai == 1)
			ds[i] = new CSanXuat;
		else if (loai == 2)
			ds[i] = new CQuanLy;
		ds[i]->Nhap();
	}
}


void CCongTy::Xuat()
{
	cout << "Danh sach cac nhan vien trong cong ty: "<<endl;
	for (int i = 0; i < n; i++)
		ds[i]->Xuat();
	
}

float CCongTy::Luong() {
	float Tong = 0;
	for (int i = 0; i < n; i++)
	{
		Tong += ds[i]->Luong();
	}
	return Tong;
}


CNhanVien* CCongTy::TimNhanVien(string hoten)
{
	for (int i = 0; i < n; i++)
	{
		CNhanVien* kq = ds[i]->TimNhanVien(hoten);
		if (kq != NULL)
			return kq;
	}
	return NULL;
}