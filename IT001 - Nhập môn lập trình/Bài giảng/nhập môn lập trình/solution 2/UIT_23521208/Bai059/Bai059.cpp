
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
	int dem = 0;
	int t = n;
	while (t!=0 )
	{
		dem = dem + 1;
		t = t / 10;

	}
	cout << "so luong  la" << dem;
	system("pause");
	return 0;
}
