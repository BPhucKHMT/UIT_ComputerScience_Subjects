#include "CDate.h"

void CDate::Nhap()
{
	cout << "Nhap ngay ";
	cin >> ngay;
	cout << "Nhap thang ";
	cin >> thang;
	cout << "Nhap nam ";
	cin >> nam;

}

void CData::Xuat()
{
	cout << ngay << "/" << thang << "/" << nam;
}