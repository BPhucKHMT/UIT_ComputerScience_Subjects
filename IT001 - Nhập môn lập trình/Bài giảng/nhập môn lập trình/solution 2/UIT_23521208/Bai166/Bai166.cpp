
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
	int t = 1;
	int k = 1;
	while (2 * t <= n)
	{
		t = t * 2;
		k = k + 1;

	}
	cout << "Max k la  " << k;


	system("pause");
	return 0;
}
