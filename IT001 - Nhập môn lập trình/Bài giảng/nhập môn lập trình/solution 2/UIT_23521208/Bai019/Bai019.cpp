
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
	float x5 = x4 * x;
	float x8 = x4 * x4;
	float x13 = x8 * x5;
	cout << "x13 la" << x13;
	system("pause");
	return 0;
}
