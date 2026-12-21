
#include <iostream>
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
	int i = 2;
	while (i <= 2 * n+1)
	{
		s = s + (float)1 / i;
		i = i + 2;
	}
	cout << "S la " << s;
	system("pause");
	return 0;
}
