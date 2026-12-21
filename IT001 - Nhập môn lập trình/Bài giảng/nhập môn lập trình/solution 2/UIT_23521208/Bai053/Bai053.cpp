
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
	int i = 1;
	while (i <= n)
	{
		if (n % i == 0)
			cout<<i;
		i = i + 2;

	}
	
	system("pause");
	return 0;
}
