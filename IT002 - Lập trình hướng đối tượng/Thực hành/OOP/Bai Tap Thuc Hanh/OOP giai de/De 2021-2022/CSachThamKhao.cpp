#include "CSachThamKhao.h"

void CSachThamKhao::Nhap()
{
	CSach::Nhap();
	cout << "Nhap tien thue ";
	cin >> TienThue;

}

void CSachThamKhao::Xuat()
{
	cout << "Thong tin cua sach tham khao la: " << endl;
	CSach::Xuat();
	cout << "Tien thue la: " << TienThue << endl;
}

float CSachThamKhao::ThanhTien()
{
	return (SoLuong * DonGia + TienThue);
}