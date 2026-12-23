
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
	if (x + y > z && y + z > x && x + z > y)
	{
		if (x == y && y == z)
			cout << "Deu ";
		else if ((x * x == y * y + z * z) or (y * y == x * x + z * z) or (z * z == y * y + x * x))
		{
			if (x == y or y == z or z == x)
				cout << "Vuong can";
			else
				cout << "Vuong";
		}
		else if (x == y or y == z or z == x)
			cout << "Can ";
		else
			cout << "Thuong";
	}
	else
		cout << "Ko";

	system("pause");
	return 0;
}
