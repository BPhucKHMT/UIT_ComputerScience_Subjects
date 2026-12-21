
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
	int at = 2;
	int i = 2;
	int ahh;
	while (i <= n)
	{
		 ahh = at + 2 * i + 1;
		i = i + 1;
		at = ahh;

	}
	cout << " Ket qua la " << ahh ;
	system("pause");
	return 0;
}
