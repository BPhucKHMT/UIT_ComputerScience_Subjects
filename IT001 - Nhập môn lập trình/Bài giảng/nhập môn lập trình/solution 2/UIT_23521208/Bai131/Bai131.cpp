
#include <iostream>
#include <iomanip>
#include <cmath>
#define _USE_MATH_DEFINES
#include <math.h>
using namespace std;

int main()
{
	float xA;
	cout << "Nhap xA: ";
	cin >> xA;
	float yA;
	cout << "Nhap yA: ";
	cin >> yA;
	float xB;
	cout << "Nhap xB: ";
	cin >> xB;
	float yB;
	cout << "Nhap yB: ";
	cin >> yB;
	float xC;
	cout << "Nhap xC: ";
	cin >> xC;
	float yC;
	cout << "Nhap yC: ";
	cin >> yC;
	float a = sqrt((xB - xA) * (xB - xA) + (yB - yA) * (yB - yA));
	float b = sqrt((xC - xB) * (xC - xB) + (yC - yB) * (yC - yB));
	float c = sqrt((xC - xA) * (xC - xA) + (yC - yA) * (yC - yA));
	if (a + b > c && a + c > b && b + c > a)
		cout << "La tam giac ";
	else
		cout << "Ko la tam giac ";
	system("pause");
	return 0;
}
