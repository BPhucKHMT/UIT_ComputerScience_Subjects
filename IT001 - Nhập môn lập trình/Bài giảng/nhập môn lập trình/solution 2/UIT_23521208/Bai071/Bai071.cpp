
#include <iostream>
#include <iomanip>
#include <cmath>
#define _USE_MATH_DEFINES
#include <math.h>
using namespace std;
int main()
{
	float x;
	cout << "Nhap x";
	cin >> x;
	int n;
	cout << "Nhap n";
	cin >> n;
	float s = x;
	float t = x;
	int i = 3;

	while (i <= 2 * n+1)
	{
		t = t * x * x;
		s = s + t;
		i = i + 2;

	}	
	cout << " Tong la " << s;
	system("pause");
	return 0;
}
