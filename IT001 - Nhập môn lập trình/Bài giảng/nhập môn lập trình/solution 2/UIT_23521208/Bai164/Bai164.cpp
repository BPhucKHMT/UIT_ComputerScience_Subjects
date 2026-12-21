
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
	float s = 1;
	int i = 1;
	while (i<=n)
	{
		s = float(1) / (1 + s);
		i++;
	}
	cout << "Tong la " << s;


	system("pause");
	return 0;
}
