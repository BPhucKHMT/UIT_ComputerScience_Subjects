#include "CChiTietDon.h"


void CChiTietDon::Nhap()
{
	CChiTiet::Nhap();
	cout << "Nhap gia tien ";
	cin >> GiaTien;

}

void CChiTietDon::Xuat()
{
	CChiTiet::Xuat();
	cout << "Gia tien: " << GiaTien;
}

float CChiTietDon::TriGia()
{
	return GiaTien;
}

CChiTiet* CChiTietDon::TimKiem(string ms)
{
	if (MaSo.compare(ms) == 0)
		return this;
	return NULL;
}

int CChiTietDon::SoLuongChiTietDon()
{
	return 1;
}