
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
	int s = 0;
	int k = 0;
	while ( s+k+1 < n)
	{
		k = k + 1;
		s = s + k;
	}
	cout << "So can tim la  " << s;


	system("pause");
	return 0;
}
