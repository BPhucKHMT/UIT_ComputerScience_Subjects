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
PHANSO TimPhanSoLonNhat(PHANSO , PHANSO); // xem phan so nao lon hon

int main()
{
	PHANSO ps1;
	Nhap(ps1);
	PHANSO ps2;
	Nhap(ps2);
	PHANSO kq = TimPhanSoLonNhat(ps1, ps2);
	Xuat(ps1);
	Xuat(ps2);
	cout << "Phan so lon nhat la: " ;
	Xuat(kq);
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

PHANSO TimPhanSoLonNhat(PHANSO ps1 , PHANSO ps2)
{
	float kq1 = (float)ps1.tu / ps1.mau; 
	float kq2 = (float)ps2.tu / ps2.mau;
	if (kq1 > kq2)
		return ps1; 
	else if (kq1 < kq2)
		return ps2;
	return ps1; // neu 2 phan so bang nhau 
	
}