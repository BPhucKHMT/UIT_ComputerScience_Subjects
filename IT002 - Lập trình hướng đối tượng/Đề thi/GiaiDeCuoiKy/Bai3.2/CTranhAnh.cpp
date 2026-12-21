#include "CTranhAnh.h"


void CTranhAnh::Nhap()
{
	CSanPham::Nhap();
	cout << "Nhap kich thuoc buc tranh: " << endl;
	cout << "Nhap chieu cao ";
	cin >> ChieuCao;
	cout << "Nhap chieu rong ";
	cin >> ChieuRong;
	cin.ignore();
	cout << "Nhap ten hoa si ";
	getline(cin, TenHoaSi);
}

void CTranhAnh::Xuat()
{
	CSanPham::Xuat();
	cout << "Kich thuoc buc tranh " << ChieuCao << "x" << ChieuRong << endl;
	cout << "Tranh duoc ve boi hoa si: " << TenHoaSi << endl;

}

float CTranhAnh::TinhTien()
{
	return GiaBan;
}