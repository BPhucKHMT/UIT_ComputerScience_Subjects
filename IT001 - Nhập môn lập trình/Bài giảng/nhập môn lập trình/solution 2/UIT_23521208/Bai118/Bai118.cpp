
#include <iostream>
#include <iomanip>
#include <cmath>
#define _USE_MATH_DEFINES
#include <math.h>
using namespace std;

int main()
{
	int n;
	cout << "Nhap n ";
	cin >> n;
	float at = 2;
	int i = 2;
	float ahh;
	while (i <= n)
	{
		ahh = (float)((-9 * at - 24) / (5 * at + 13));
		i = i + 1;
		at = ahh;

	}
	cout << " Ket qua la " << ahh;
	system("pause");
	return 0;
}
