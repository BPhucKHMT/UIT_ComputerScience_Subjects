#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

struct PhanSo
{
	int tu;
	int mau;
};
typedef struct PhanSo PHANSO;

void Nhap(PHANSO&);
void Xuat(PHANSO);
int UCLN(int, int);
void RutGon(PHANSO&);
PHANSO operator+ (PHANSO, PHANSO);
PHANSO operator- (PHANSO, PHANSO);
PHANSO operator* (PHANSO, PHANSO);
PHANSO operator/ (PHANSO, PHANSO);

int main()
{
	PHANSO ps1 , ps2;
	cout << "Nhap phan so thu nhat: \n";
	Nhap(ps1);
	cout << "Nhap phan so thu hai: \n";
	Nhap(ps2);
	PHANSO temp;
	
	cout << "Tong la  " << endl;
	temp = ps1 + ps2;
	Xuat(temp);
	cout << endl;

	cout << "Hieu la " << endl;
	temp = ps1 - ps2;
	Xuat(temp);
	cout << endl;

	cout << "Tich la " << endl;
	temp = ps1 * ps2;
	Xuat(temp);
	cout << endl;

	cout << "Thuong la " << endl;
	temp = ps1 / ps2;
	Xuat(temp);
	cout << endl;
	return 0;

}

void Nhap(PHANSO& ps)
{
	cout << "Nhap tu ";
	cin >> ps.tu;
	cout << "Nhap mau ";
	cin >> ps.mau;
}

void Xuat(PHANSO ps)
{
	cout << ps.tu << "/" << ps.mau << "\n";
}

int UCLN(int a, int b)
{
	a = abs(a);
	b = abs(b);
	while (a * b != 0)
	{
		if (a > b)
			a = a - b;
		else
			b = b - a;
	}
	return a + b;
}

void RutGon(PHANSO& ps)
{
	int ucln = UCLN(ps.tu, ps.mau);
		ps.tu = ps.tu / ucln;
		ps.mau = ps.mau / ucln;
}

PHANSO operator+(PHANSO ps1, PHANSO ps2)
{
	PHANSO temp;
	temp.tu = ps1.tu * ps2.mau + ps2.tu * ps1.mau;
	temp.mau = ps1.mau * ps2.mau;
	RutGon(temp);
	return temp;
}

PHANSO operator-(PHANSO ps1, PHANSO ps2)
{
	PHANSO temp;
	temp.tu = ps1.tu * ps2.mau - ps2.tu * ps1.mau;
	temp.mau = ps1.mau * ps2.mau;
	RutGon(temp);
	return temp;
}

PHANSO operator*(PHANSO ps1, PHANSO ps2)
{
	PHANSO temp;
	temp.tu = ps1.tu * ps2.tu;
	temp.mau = ps1.mau * ps2.mau;
	RutGon(temp);
	return temp;
}

PHANSO operator/(PHANSO ps1, PHANSO ps2)
{
	PHANSO temp;
	temp.tu = ps1.tu * ps2.mau;
	temp.mau = ps1.mau * ps2.tu;
	RutGon(temp);
	return temp;
}

