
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
		ahh = (float)(((at * at) + 2) / (2 * at));
		i = i + 1;
		at = ahh;

	}
	cout << " Ket qua la " << ahh;
	system("pause");
	return 0;
}
