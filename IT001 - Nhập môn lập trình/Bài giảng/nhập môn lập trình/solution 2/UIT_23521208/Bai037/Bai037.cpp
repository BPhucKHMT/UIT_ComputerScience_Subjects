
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
	int s = 0;
	int i = 1;
	while (i <= n)
	{
		s = s + pow(i, 3);
		i = i + 1;
	}
	cout << "S la " << s;
	system("pause");
	return 0;
}
