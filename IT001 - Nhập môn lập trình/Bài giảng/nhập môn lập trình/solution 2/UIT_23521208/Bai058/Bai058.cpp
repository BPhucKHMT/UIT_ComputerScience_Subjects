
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
	int s = 0;
	int t = n;
	while (t!=0)
	{
		int dv = t % 10;
		s = s + dv;
		t = t / 10;

	}
	cout << "S la" << s;
	system("pause");
	return 0;
}
