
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
	int att = -1;
	int at = 3;
	int t = 2;
	int i = 2;
	int ahh;
	while (i <= n)
	{
		t = t * 2;
		ahh = 5 * t + 5 * at - att; 
		i = i + 1;
		att = at;
		at = ahh;

	}
	cout << " Ket qua la " << ahh;
	system("pause");
	return 0;
}
