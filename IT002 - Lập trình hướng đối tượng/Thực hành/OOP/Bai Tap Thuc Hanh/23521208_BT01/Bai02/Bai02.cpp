#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

struct DiemKhongGian
{
	float x;
	float y;
	float z;
};
typedef struct DiemKhongGian DIEMKHONGGIAN;

void Nhap(DIEMKHONGGIAN&);
void Xuat(DIEMKHONGGIAN);
float KhoangCach(DIEMKHONGGIAN, DIEMKHONGGIAN);

int main()
{
	DIEMKHONGGIAN p;
	Nhap(p);
	DIEMKHONGGIAN q;
	Nhap(q);
	Xuat(p);
	Xuat(q);
	cout << "\n Khoang cach la " << KhoangCach(p, q);
	return 0;
}

void Nhap(DIEMKHONGGIAN& p)
{
	cout << "Nhap x ";
	cin >> p.x;
	cout << "Nhap y ";
	cin >> p.y;
	cout << "Nhap z ";
	cin >> p.z;
}

void Xuat(DIEMKHONGGIAN p)
{
	cout << "\n x = " << p.x;
	cout << "\n y = " << p.y;
	cout << "\n z = " << p.z;
}

float KhoangCach(DIEMKHONGGIAN p, DIEMKHONGGIAN q)
{
	return sqrt((q.x - p.x) * (q.x - p.x) + (q.y - p.y) * (q.y - p.y) + (q.z - p.z) * (q.z - p.z));
}