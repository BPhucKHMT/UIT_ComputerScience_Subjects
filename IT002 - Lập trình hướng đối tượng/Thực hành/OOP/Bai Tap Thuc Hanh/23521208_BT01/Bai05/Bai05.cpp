#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

struct SoPhuc
{
	float thuc;
	float ao;
};
typedef struct SoPhuc SOPHUC;

void Nhap(SOPHUC&);
void Xuat(SOPHUC);
SOPHUC operator+ (SOPHUC, SOPHUC);
SOPHUC operator- (SOPHUC, SOPHUC);
SOPHUC operator* (SOPHUC, SOPHUC);
SOPHUC operator/ (SOPHUC, SOPHUC);

int main()
{
	SOPHUC z1;
	cout << "Nhap so phuc thu 1 \n";
	Nhap(z1);
	SOPHUC z2;
	cout << "Nhap so phuc thu 2 \n";
	Nhap(z2);
	SOPHUC temp;

	cout << "Tong la  " << endl;
	temp = z1 + z2;
	Xuat(temp);
	cout << endl;

	cout << "Hieu la " << endl;
	temp = z1 - z2;
	Xuat(temp);
	cout << endl;

	cout << "Tich la " << endl;
	temp = z1 * z2;
	Xuat(temp);
	cout << endl;

	cout << "Thuong la " << endl;
	temp = z1 / z2;
	Xuat(temp);
	cout << endl;

	return 0;
}

void Nhap(SOPHUC& z)
{
	cout << "Nhap thuc ";
	cin >> z.thuc;
	cout << "Nhap ao ";
	cin >> z.ao;
}

void Xuat(SOPHUC x)
{
	cout << x.thuc << " + " << x.ao << "i\n";
}

SOPHUC operator+(SOPHUC z1, SOPHUC z2)
{
	SOPHUC temp;
	temp.thuc = z1.thuc + z2.thuc;
	temp.ao = z1.ao + z2.ao;
	return temp;
}

SOPHUC operator-(SOPHUC z1, SOPHUC z2)
{
	SOPHUC temp;
	temp.thuc = z1.thuc - z2.thuc;
	temp.ao = z1.ao - z2.ao;
	return temp;
}

SOPHUC operator*(SOPHUC z1, SOPHUC z2)
{
	SOPHUC temp;
	temp.thuc = (z1.thuc * z2.thuc - z1.ao * z2.ao);
	temp.ao = (z1.thuc * z2.ao + z1.ao * z2.thuc);
	return temp;
}

SOPHUC operator/(SOPHUC z1, SOPHUC z2)
{
	SOPHUC temp;
	temp.thuc = (z1.thuc * z2.thuc + z1.ao * z2.ao) / (z2.thuc * z2.thuc + z2.ao * z2.ao);
	temp.ao = (z1.ao * z2.thuc - z1.thuc * z2.ao) / (z2.thuc * z2.thuc + z2.ao * z2.ao);
	return temp;
}


