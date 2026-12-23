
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
	int t = n;
	while (t % 2 == 0)
	{
		t = t / 2;
		
	}
	cout << "Uoc so le lon nhat la " << t;


	system("pause");
	return 0;
}
