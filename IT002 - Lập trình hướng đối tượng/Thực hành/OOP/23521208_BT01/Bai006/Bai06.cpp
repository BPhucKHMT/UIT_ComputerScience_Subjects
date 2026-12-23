#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

struct Ngay
{
	int ngay;
	int thang;
	int nam;
};
typedef struct Ngay NGAY;

void Nhap(NGAY&);
void Xuat(NGAY);

bool LaNamNhuan(int);
int SoNgayToiDaTrongThang(NGAY); 
int NgayNamNhuan(NGAY); // tra ve 366 hoac 365 ngay
int STT_TrongNam(NGAY);
int STT(NGAY); // tinh tu ngay 1/1/1;
NGAY TimNgay(int Nam, int stt);// tim ngay bt stt va nam
NGAY TimNgay(int);// tim ngay bang cach dua vao 1 so TT
NGAY NgayKeTiep(NGAY);

int main()
{
	NGAY x;
	Nhap(x);
	NGAY temp = NgayKeTiep(x);
	cout << "Ngay ke tiep  la ngay ";
	Xuat(temp);
	return 0;

}

void Nhap(NGAY& x)
{
	cout << "Nhap ngay";
	cin >> x.ngay;
	cout << "Nhap thang";
	cin >> x.thang;
	cout << "Nhap nam";
	cin >> x.nam;
}	

void Xuat(NGAY x)
{
	cout << x.ngay << "/" << x.thang << "/" << x.nam<<"\n";
}

int SoNgayToiDaTrongThang(NGAY x)
{
	switch (x.thang)
	{
	case 1: case 3: case 5:case 7: case 8: case 10: case 12:
		return 31;
		break;
	case 2:
		if (LaNamNhuan(x.nam))
			return 29;

		else
			return 28;
		break;
	default:
		return 30;
	}
}

bool LaNamNhuan(int nam)
{
	if (nam % 4 == 0 && nam % 100 != 0)
		return 1;
	if (nam % 400 == 0)
		return 1;
	return 0;
}

int STT_TrongNam(NGAY x)
{
	int Sum = x.ngay;
	for (int i = 1; i < x.thang; i++)
	{
		NGAY temp = { 1,i,x.nam };
		Sum += SoNgayToiDaTrongThang(temp);
	}
	return Sum;
}

int STT(NGAY x)
{
	int sum = 0;
	for (int i = 1; i < x.nam; i++)
	{
		if (LaNamNhuan(i))
			sum += 366;
		else
			sum += 365;
	}
	sum += STT_TrongNam(x);
	return sum;
}

int NgayNamNhuan(NGAY x)
{
	if (LaNamNhuan(x.nam))
		return 366;
	return 365;
}

NGAY TimNgay(int Nam, int stt)
{
	NGAY temp = { 1,1,Nam };
	temp.thang = 1;
	while (stt - SoNgayToiDaTrongThang(temp) > 0)
	{
		stt = stt - SoNgayToiDaTrongThang(temp);
		temp.thang++;
	}
	temp.ngay = stt;
	return temp;
}

NGAY TimNgay(int stt)
{
	int Nam = 1;
	int sn = 365;
	while (stt - sn > 0)
	{
		stt = stt - sn;
		Nam++;
		NGAY temp = { 1,1,Nam };
		sn = NgayNamNhuan(temp);
	}
	return TimNgay(Nam, stt);
}

NGAY NgayKeTiep(NGAY x)
{
	int stt = STT(x) + 1;
	NGAY temp = TimNgay(stt);
	return temp;
}