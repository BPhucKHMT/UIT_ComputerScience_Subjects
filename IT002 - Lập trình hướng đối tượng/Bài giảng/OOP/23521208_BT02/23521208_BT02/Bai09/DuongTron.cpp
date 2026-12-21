#include <iostream>
#include "DuongTron.h"
#include "Diem.h"
using namespace std;

void DuongTron::Nhap()
{
	cout << "Nhap tam I " << endl;
	I.Nhap();
	cout << "Nhap ban kinh ";
	cin >> r;

}

void DuongTron::Xuat()
{
	cout << "\nTam I la ";
	I.Xuat();
	cout << "\nBan kinh la " << r << endl;
}

float DuongTron::ChuVi()
{
	return 2 * 3.14 * r;
}

float DuongTron::DienTich()
{
	return r * r * 3.14;

}