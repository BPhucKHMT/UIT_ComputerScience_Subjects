
#include <iostream>
#include <iomanip>
#include <cmath>
#define _USE_MATH_DEFINES
#include <math.h>
using namespace std;
int main()
{
	int n;
	cout << "Nhap n";
	cin >> n;
	int s = 1;
	int t = 1;
	int i = 1;

	while (i <= n)
	{
		t = t * i;
		s = s + i * t;
		i = i + 1;

	}
	cout << " Tong la " << s;
	system("pause");
	return 0;
}
