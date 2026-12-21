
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
	float c;
	cout << "Nhap c ";
	cin >> c;
	float x1, x2, x;
	float delta = b * b - 4 * a * c;
	if (delta <= 0)
	{
		if (delta == 0)
		{
			x = (-b) / (2*a);
			cout << "Nghiem la " << x;
		}
		else
			cout << "Vo nghiem ";
	}
	else
	{
		x1 = (-b + sqrt(delta)) / (2*a);
		x2 = (-b - sqrt(delta)) / (2*a);
		cout << "Nghiem x1 la " << x1;
		cout << "Nghiem x2 la " << x2;
	}
	system("pause");
	return 0;
}
