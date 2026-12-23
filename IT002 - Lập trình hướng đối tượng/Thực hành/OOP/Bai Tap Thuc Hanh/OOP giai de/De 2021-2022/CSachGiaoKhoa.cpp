#include "CSachGiaoKhoa.h"


void CSachGiaoKhoa::Nhap()
{
	CSach::Nhap();
	cout << "Nhap tinh trang sach (0: cu , 1: moi) ";
	cin >> TinhTrang;
}

void CSachGiaoKhoa::Xuat()
{
	cout << "Thong tin cua sach giao khoa la: " << endl;
	CSach::Xuat();
	cout << "Tinh trang sach la: ";
	if (TinhTrang == 0)
		cout << "cu";
	else
		cout << "moi";
	cout << endl;

}

float CSachGiaoKhoa::ThanhTien()
{
	float sum = 1;
	if (TinhTrang == 0)
		sum = DonGia * SoLuong *0.5;
	else if (TinhTrang == 1)
		sum = DonGia * SoLuong ;
	return sum;
}