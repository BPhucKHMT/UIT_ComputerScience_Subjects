#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

struct Diem
{
	float x;
	float y;
};
typedef struct Diem DIEM;

struct DuongTron
{
	DIEM I;
	float r;
};
typedef struct DuongTron DUONGTRON;
void Nhap(DIEM&);
void Xuat(DIEM);

void Nhap(DUONGTRON&);
void Xuat(DUONGTRON);

float KhoangCach(DIEM, DIEM);
float ChuVi(DUONGTRON);
float DienTich(DUONGTRON);

int main()
{
	DUONGTRON c;
	Nhap(c);
	Xuat(c);
	cout << "\nChu vi la " << ChuVi(c) ;
	cout << "\nDien tich la " << DienTich(c) << endl;
	return 0;
}

void Nhap(DIEM& P)
{
	cout << "Nhap toa do x ";
	cin >> P.x;
	cout << "Nhap toa do y";
	cin >> P.y;
}

void Xuat(DIEM P)
{
	cout << "(" << P.x << ", " << P.y << ")\n";
}

void Nhap(DUONGTRON& c)
{
	cout << "Nhap tam I " << endl;
	Nhap(c.I);
	cout << "Nhap ban kinh ";
	cin >> c.r;

}

void Xuat(DUONGTRON c)
{
	cout << "\nTam I la ";
	Xuat(c.I);
	cout << "\nBan kinh la " << c.r<<endl;
}

float KhoangCach(DIEM p, DIEM q)
{
	return sqrt((q.x - p.x) * (q.x - p.x) + (q.y - p.y) * (q.y - p.y));
}

float ChuVi(DUONGTRON c)
{
	
	return 2* 3.14 * c.r;
}

float DienTich(DUONGTRON  c)
{
	return c.r * c.r * 3.14;

}

