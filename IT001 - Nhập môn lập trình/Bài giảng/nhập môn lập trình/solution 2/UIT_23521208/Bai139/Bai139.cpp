
#include <iostream>
#include <iomanip>
#include <cmath>
#define _USE_MATH_DEFINES
#include <math.h>
using namespace std;

int main()
{

	float a;
	cout << "Nhap a ";
	cin >> a;
	float b;
	cout << "Nhap b ";
	cin >> b;
	float x;
	if (a == 0)
	{
		if (b == 0)
			cout << "Vo so nghiem ";
		else
			cout << "Vo nghiem ";
	}
	else
	{
		x = (-b) / a;
		cout << "Nghiem la " << x;
	}

	system("pause");
	return 0;
}
