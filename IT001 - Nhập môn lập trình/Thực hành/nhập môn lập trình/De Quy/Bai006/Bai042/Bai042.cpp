#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>

using namespace std;
bool ToanChan(int n);

int main()
{
	int n;
	cout << "Nhap n ";
	cin >> n;
	cout << ToanChan(n);
	return 0;
}
bool ToanChan(int n)
{
	n = abs(n);
	if (n <= 9)
	{
		if (n % 2 != 0)
			return false;
		return true;
	}
	bool Ktra = ToanChan(n/10) ;
	int dv = n % 10;
	if (dv % 2 != 0)
		return false;
	return Ktra;
}