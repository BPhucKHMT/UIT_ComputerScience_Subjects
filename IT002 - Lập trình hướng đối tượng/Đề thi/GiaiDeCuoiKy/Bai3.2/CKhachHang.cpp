#include "CKhachHang.h"

void CKhachHang::Nhap()
{
	cout << "Nhap ma khach hang ";
	getline(cin, MaKhachHang);
	cout << "Nhap ten khach hang ";
	getline(cin, TenKhachHang);
	cout << "Nhap so dien thoai khach hang ";
	getline(cin, SoDienThoai);
}

void CKhachHang::Xuat()
{
	cout << "Ma khach hang la " << MaKhachHang << endl;
	cout << "Ten Khach hang la " << TenKhachHang << endl;
	cout << "So dien thoai khach hang la " << SoDienThoai << endl;
}