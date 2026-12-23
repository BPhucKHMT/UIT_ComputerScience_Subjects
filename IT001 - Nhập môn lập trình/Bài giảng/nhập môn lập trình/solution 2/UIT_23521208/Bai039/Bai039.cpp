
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
	float t = 1;
	int i = 1;
	while (i <= n)
	{
		t = t * (1 + (float)1 / (i * i));
		i = i + 1;
	}
	cout << "T la " << fixed << setprecision(2) << t;
	system("pause");
	return 0;
}
