
#include <iostream>
#include <iomanip>
#include <cmath>
#define _USE_MATH_DEFINES
#include <math.h>
using namespace std;

int main()
{

	float x;
	cout << "Nhap x ";
	cin >> x;
	float f;
	if (x >= 0)
	{
		if (x <= 1)
			f = 5 * x - 7;
		else
			f = 2 * pow(x, 3) + 5 * pow(x, 2) - 8 * x + 3;
	}
	else
		f = -2 * pow(x, 3) + 6 * x + 9;
	cout << "Tong la " << f;
	system("pause");
	return 0;
}
