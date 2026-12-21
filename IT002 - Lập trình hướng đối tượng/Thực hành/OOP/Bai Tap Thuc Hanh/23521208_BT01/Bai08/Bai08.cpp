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

struct TamGiac
{
	DIEM a;
	DIEM b;
	DIEM c;
};
typedef struct TamGiac TAMGIAC;

void Nhap(DIEM&);
void Xuat(DIEM);
void Nhap(TAMGIAC&);
void Xuat(TAMGIAC);
float KhoangCach(DIEM, DIEM);
float ChuVi(TAMGIAC);
float DienTich(TAMGIAC);
DIEM TrongTam(TAMGIAC);

int main()
{
	TAMGIAC t;
	Nhap(t);
	Xuat(t);
	cout << "Chu vi la " << ChuVi(t) << endl;
	cout << "Dien tich la " << DienTich(t) << endl;
	cout << "Trong tam co toa do la " << endl;
	DIEM g = TrongTam(t);
	Xuat(g);
	return 0;
}

void Nhap(DIEM& a)
{
	cout << "Nhap toa do x ";
	cin >> a.x;
	cout << "Nhap toa do y";
	cin >> a.y;
}

void Xuat(DIEM P)
{
	cout << "(" << P.x << ", " << P.y << ")\n";
}

void Nhap(TAMGIAC& t)
{
	cout << "Nhap diem a " << endl;
	Nhap(t.a);
	cout << "Nhap diem b" << endl;
	Nhap(t.b);
	cout << "Nhao diem c" << endl;
	Nhap(t.c);

}

void Xuat(TAMGIAC t)
{
	cout << "Diem A: ";
	Xuat(t.a);
	cout << "Diem B: ";
	Xuat(t.b);
	cout << "Diem C: ";
	Xuat(t.c);
}

float KhoangCach(DIEM p, DIEM q)
{
	return sqrt((q.x - p.x) * (q.x - p.x) + (q.y - p.y) * (q.y - p.y));
}

float ChuVi(TAMGIAC p)
{
	float a = KhoangCach(p.a, p.b);
	float b = KhoangCach(p.a, p.c);
	float c = KhoangCach(p.b, p.c);
	return a + b + c;
}

float DienTich(TAMGIAC p)
{
	float a = KhoangCach(p.a, p.b);
	float b = KhoangCach(p.a, p.c);
	float c = KhoangCach(p.b, p.c);
	float P = ChuVi(p) / 2; // nua chu vi
	return sqrt(P * (P - a) * (P - c) * (P - b));

}

DIEM TrongTam(TAMGIAC p)
{
	DIEM g;
	g.x = (p.a.x + p.b.x + p.c.x) / 3;
	g.y = (p.a.y + p.b.y + p.c.y) / 3;
	return g;
}

