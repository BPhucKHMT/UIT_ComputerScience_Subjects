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
int KiemTra(PHANSO);

int main()
{
	PHANSO ps;
	Nhap(ps);
	int kq = KiemTra(ps);
	Xuat(ps);
	switch (kq)
	{
	case 1: cout << "\nPhan so > 0 ";
		break;
	case -1: cout << "\nPhan so < 0";
		break;
	case 0: cout << "\nPhan so = 0";
		break;
	}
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
	cout << "Tu so = " << ps.tu << "\n";
	cout << "Mau so = " << ps.mau;
}

int KiemTra(PHANSO ps)
{
	if (ps.tu * ps.mau > 0)
		return 1;
	else if (ps.tu * ps.mau < 0)
		return -1;
	return 0;
}