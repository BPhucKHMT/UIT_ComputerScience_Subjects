#include "CCD.h"

void CCD :: Nhap()
{
	CSanPham::Nhap();
	cin.ignore();
	cout << "Nhap ten ca si ";
	getline(cin, TenCaSi);
	cout << "Nhap ten don vi san xuat ";
	getline(cin, TenDV);
}

void CCD::Xuat()
{
	CSanPham::Xuat();
	cout << "Ten ca si la " << TenCaSi << endl;
	cout << "Ten don vi san xuat la " << TenDV << endl;
}

float CCD::TinhTien()
{
	return GiaBan;
}