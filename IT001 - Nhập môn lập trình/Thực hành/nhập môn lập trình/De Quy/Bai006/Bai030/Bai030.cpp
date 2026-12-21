#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>

using namespace std;
int Tong(int n);
int main()
{
	int n;
	cout << "Nhap n ";
	cin >> n;
	cout << "Tong la " << Tong(n);
	return 0;
}
int Tong(int n)
{
	if (n == 1)
		return 2;
	return Tong(n - 1) + 2 * n + 1;
}