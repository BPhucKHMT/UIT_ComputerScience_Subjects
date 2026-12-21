#include <iostream>
#include "CThuMuc.h"
#include "CODia.h"
using namespace std;

int main()
{
	CThuMuc F;
	F.Nhap();
	F.Xuat();
	cout << "Tong dung luong cua cay thu muc: " << F.TongDungLuong() << endl;
	cout << "So luong tap tin: " << F.DemTapTin() << endl;
	cout << "So luong thu muc: " << F.DemThuMuc() << endl;


	return 0;
}