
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
	bool dk1 = ((n % 4 == 0) && (n % 100 != 0));
	bool dk2 = (n % 400 == 0);
	if (dk1 or dk2)
		cout << 1;
	else
		cout << 0;

	system("pause");
	return 0;
}
