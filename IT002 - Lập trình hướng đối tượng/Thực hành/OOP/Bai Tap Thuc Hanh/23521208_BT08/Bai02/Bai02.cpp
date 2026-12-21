#include <iostream>
#include "CNhanVien.h"
#include "CCongTy.h"
using namespace std;

int main()
{
	CCongTy a;
	a.Nhap();
	a.Xuat();
	cout << "\nTong luong cua cong ty la " << fixed << setprecision(2) << a.Luong() << endl;

	cout << "\nNhap ho ten nhan vien can tim: ";
	cin.ignore();
	string hoten;
	getline(cin, hoten);
	CNhanVien* kq = a.TimNhanVien(hoten);
	if (kq != NULL)
	{
		cout << "Tim thay Nhan vien: ";
		(*kq).Xuat();
	}
	else
		cout << "Khong tim thay nhan vien ";
	return 0;

}