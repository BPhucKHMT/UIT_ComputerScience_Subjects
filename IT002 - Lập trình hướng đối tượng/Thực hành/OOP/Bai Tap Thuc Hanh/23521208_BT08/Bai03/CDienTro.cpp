#include "CDienTro.h"

void CDienTro::Nhap()
{
	cin.ignore();
	cout << "Nhap ma so thiet bi: ";
	getline(cin, MaSoThietBi);
	cout << "Nhap do do dien tro ";
	cin >> GiaTriDienTro;
}

void CDienTro::Xuat()
{
	cout <<"Ma so thiet bi: " << MaSoThietBi << endl;
	cout << "Do do dien tro: " << GiaTriDienTro << endl;
}

float CDienTro::DienTroTuongDuong()
{
	return GiaTriDienTro;
}