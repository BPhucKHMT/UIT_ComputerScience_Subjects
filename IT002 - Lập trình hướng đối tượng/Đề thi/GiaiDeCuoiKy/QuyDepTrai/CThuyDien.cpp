#include "CThuyDien.h"

void CThuyDien::Nhap()
{
	CNguonDien::Nhap();
	cout << "Nhap so luong may ";
	cin >> SoLuongMay;
	cout << "Nhap tich nang (0.Khong , 1.Co) ";
	cin >> TichNang;
}

void CThuyDien::Xuat()
{
	cout << "Thong tin nguon thuy dien: " << endl;
	CNguonDien::Xuat();
	cout << "So luong may la " << SoLuongMay << endl;
	if (TichNang == 1)
		cout << "Co tich nang " << endl;
	else
		cout <<"Khong co tich nang "<<endl;
}