#include "CSanPham.h"

void CSanPham::Nhap()
{
	cout << "Nhap ma so ";
	getline(cin, MaSo);
	cout << "Nhap tieu de ";
	getline(cin, TieuDe);
	cout << "Nhap gia ban ";
	cin >> GiaBan;
}

void CSanPham::Xuat()
{
	cout << "Ma so:  " << MaSo << endl;
	cout << "Tieu de: " << TieuDe << endl;
	cout << "Gia ban: " << GiaBan << endl;
}

