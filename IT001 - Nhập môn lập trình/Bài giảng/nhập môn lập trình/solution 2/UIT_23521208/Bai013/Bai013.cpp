
#include <iostream>
#include <cmath>
#define _USE_MATH_DEFINES
#include <math.h>
using namespace std;
int main()
{
	float x;
	cout << "Nhap x";
	cin >> x;
	float x2 = x * x;
	float x4 = x2 * x2;
	float x8 = x4 * x4;
	float x7 = x8 / x;
	cout << "x7 la" << x7;
	system("pause");
	return 0;
}
