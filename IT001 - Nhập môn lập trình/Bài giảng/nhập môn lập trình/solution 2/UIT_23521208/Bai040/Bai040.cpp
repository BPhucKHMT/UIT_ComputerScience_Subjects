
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
	int i = 1;
	while (i <= n)
	{
		s = s + i * (i + 1);
		i = i + 1;
	}
	cout << "S la " << s;
	system("pause");
	return 0;
}
