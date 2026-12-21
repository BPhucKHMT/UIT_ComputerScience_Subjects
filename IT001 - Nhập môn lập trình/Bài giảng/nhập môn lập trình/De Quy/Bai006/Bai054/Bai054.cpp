#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>

using namespace std;
double TinhTong(int , double );

int main()
{
	double x;
	cout << "Nhap x ";
	cin >> x;
	int n;
	cout << "Nhap n ";
	cin >> n;
	
	cout << TinhTong(n,x);

	return 0;
}

double TinhTong(int n , double x)
{
	if (n == 0)
		return 0;
	if (n == 1)
		return x * x;
	return  (1 + x * x) * (TinhTong(n - 1, x)) - (x * x) * (TinhTong(n - 2, x));

}

