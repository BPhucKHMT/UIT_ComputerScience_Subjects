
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
	int dt = n;
	while (dt >= 10)
		dt = dt / 10;
	
	int dem = 0;
	int t = n;
	while (t != 0)
	{
		int dv = t % 10;
		if (dv == dt)
		{
			dem = dem + 1;
		}
		t = t / 10;
	}
	cout << "So luong la " << dem;
	system("pause");
	return 0;
}
