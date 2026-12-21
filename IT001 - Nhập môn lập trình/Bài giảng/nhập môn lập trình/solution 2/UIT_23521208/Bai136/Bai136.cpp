
#include <iostream>
#include <iomanip>
#include <cmath>
#define _USE_MATH_DEFINES
#include <math.h>
using namespace std;

int main()
{

	int x;
	cout << "Nhap x ";
	cin >> x;
	int y;
	cout << "Nhap y ";
	cin >> y;
	int n = x;
	
	while (n <= y)
	{
		bool dk1 = ((n % 4 == 0) && (n % 100 != 0));
		bool dk2 = (n % 400 == 0);
		if (dk1 or dk2 == true)
		{
			cout << setw(4) << n;
		}
		
		n++;
	}
	system("pause");
	return 0;
}
