#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>

using namespace std;
int DemSoLe(int n);
int main()
{
	int n;
	cout << "Nhap n ";
	cin >> n;
	cout << DemSoLe(n);
	return 0;
}
int DemSoLe(int n)
{
	n = abs(n);
	if (n == 0)
		return 0;
	int dem = DemSoLe(n / 10);
	int dv = n % 10;
	if (dv % 2 != 0)
		 dem++;
	return dem;
}