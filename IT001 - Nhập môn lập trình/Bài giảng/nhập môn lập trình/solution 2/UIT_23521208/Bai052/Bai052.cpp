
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
	int dem = 0;
	int i = 1;
	while (i <= n)
	{
		if (n % i == 0)
			dem = dem + 1;
		i = i + 1;

	}
	cout << " so luong la" << dem;
	system("pause");
	return 0;
}
