#include"CHoaDon.h"
#include "CCuaHang.h"

int main()
{
	CCuaHang m;
	m.Nhap();
	m.Xuat(); cout << endl;
	cout << "Tong so tien cua cac hoa don la " << m.TinhTien() << endl;
	m.TimMax();
	return 0;
}