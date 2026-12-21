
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
	if (x >= 5)
		f = 2 * x * x + 5 * x + 9;
	else
		f = -2 * x * x + 4 * x - 9;
	cout << "Tong la " << f;
	system("pause");
	return 0;
}
