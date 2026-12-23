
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
	float s = 0;
	int t = 1;
	int i = 1;
	while (i <= n)
	{
		t = t * i;
		s = s + pow((t + s), (float)1 / (i + 1));
		i = i + 1;

	}
	cout << " Tong la " << s;
	system("pause");
	return 0;
}
