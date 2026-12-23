#include <iostream>
using namespace std;
#include "CChiTietDon.h"
#include "CMay.h"
int main()
{
	CMay m;
	m.Nhap();
	m.Xuat();
	cout << endl;
	cout << "Tong gia tri cua cac  chi tiet trong may la " << m.TriGia() << endl;
	string ms;
	cout << "Nhap ma so chi tiet can tim ";
	cin >> ms;
	CChiTiet* kq = m.TimKiem(ms);
	if (kq != NULL)
	{
		cout << "Tim thay !";
		(*kq).Xuat();
	}
	else
		cout << "KHong tim thay ! ";
	cout << endl;
	cout << "Tong so luong chi tiet don la " << m.SoLuongChiTietDon();
	return 0;
}