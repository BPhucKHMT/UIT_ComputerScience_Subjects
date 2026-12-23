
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
	float y;
	cout << "Nhap y ";
	cin >> y;
	float z;
	cout << "Nhap z ";
	cin >> z;
	if (x <= y and y <= z)
		cout << "BDT dung";
	else
		cout << "BDT sai";

	system("pause");
	return 0;
}
