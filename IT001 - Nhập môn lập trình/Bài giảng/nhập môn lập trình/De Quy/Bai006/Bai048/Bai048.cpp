#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>

using namespace std;
int TinhTong(int);

int main()
{
	int n;
	cout << "Nhap n ";
	cin >> n;
	cout << TinhTong(n);

	return 0;
}

int TinhTong( int n)
{
	if (n == 0)
		return -1;
	if (n == 1)
		return 3;
	return 5 * (TinhTong(n -1 )) + 6 * (TinhTong(n - 2));

}

