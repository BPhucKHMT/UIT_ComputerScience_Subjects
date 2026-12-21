#include <iostream>
#include "Ngay.h"
using namespace std;

Ngay::Ngay()
{
	ngay = thang = nam = 1;
}

Ngay::Ngay(int ngay, int thang, int nam)
{
	this->ngay = ngay;
	this->thang = thang;
	this->nam = nam;
}

void Ngay::Nhap()
{
	cout << "Nhap ngay";
	cin >> ngay;
	cout << "Nhap thang";
	cin >> thang;
	cout << "Nhap nam";
	cin >> nam;
}

void Ngay::Xuat()
{
	cout << ngay << "/" << thang << "/" << nam << "\n";
}

bool Ngay::LaNamNhuan()
{
	if (nam % 4 == 0 && nam % 100 != 0)
		return 1;
	if (nam % 400 == 0)
		return 1;
	return 0;
}

int Ngay::SoNgayToiDaTrongThang()
{
	switch (thang)
	{
	case 1: case 3: case 5:case 7: case 8: case 10: case 12:
		return 31;
		break;
	case 2:
		if ((*this).LaNamNhuan())
			return 29;

		else
			return 28;
		break;
	default:
		return 30;
	}
}


int Ngay::STT_TrongNam()
{
	int Sum = ngay;
	for (int i = 1; i < thang; i++)
	{
		NGAY temp = { 1,i,nam };
		Sum += temp.SoNgayToiDaTrongThang();
	}
	return Sum;
}

int Ngay::STT()
{
	int sum = 0;
	for (int i = 1; i < nam; i++)
	{
		NGAY temp = { 1,1,i };
		if (temp.LaNamNhuan())
			sum += 366;
		else
			sum += 365;
	}
	sum += (*this).STT_TrongNam();
	return sum;
}

int Ngay::NgayNamNhuan()
{
	if ((*this).LaNamNhuan())
		return 366;
	return 365;
}

NGAY Ngay::TimNgay(int Nam, int stt)
{
	NGAY temp = { 1,1,Nam };
	temp.thang = 1;
	while (stt - temp.SoNgayToiDaTrongThang() > 0)
	{
		stt = stt - temp.SoNgayToiDaTrongThang();
		temp.thang++;
	}
	temp.ngay = stt;
	return temp;
}

NGAY Ngay::TimNgay(int stt)
{
	int Nam = 1;
	int sn = 365;
	while (stt - sn > 0)
	{
		stt = stt - sn;
		Nam++;
		NGAY temp = { 1,1,Nam };
		sn = temp.NgayNamNhuan();
	}
	NGAY temp = { 1,1,Nam };
	return temp.TimNgay(Nam, stt);
}

NGAY Ngay::NgayTruocDo()
{
	int stt = this->STT() - 1;
	NGAY temp = this->TimNgay(stt);
	return temp;
}