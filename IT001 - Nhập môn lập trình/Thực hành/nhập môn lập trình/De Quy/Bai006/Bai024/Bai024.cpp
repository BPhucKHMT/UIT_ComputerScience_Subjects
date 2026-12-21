#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>

using namespace std;
int TongChan(int n);

int main()
{
	int n;
	cin >> n;
	cout << "Tong la " << TongChan(n);
}

int TongChan(int n)
{
	n = abs(n);
	if (n <= 9)
	{
		if (n % 2 == 0)
			return n;
		return 0;
	}
	int s = TongChan(n / 10);
	int dv = n % 10;
	if (dv % 2 == 0)
		s = s + dv;
	return s;
}