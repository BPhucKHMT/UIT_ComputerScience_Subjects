#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>

using namespace std;
int ChinhHop(int, int);

int main()
{
	int n;
	cout << "Nhap n";
	cin >> n;
	int k;
	cout << "Nhap k ";
	cin >> k;
	cout << ChinhHop(n, k);
	return 0;
}

int ChinhHop(int n, int k)
{
	if (n < (n - k + 1))
		return n - k + 1;
	int s = 1;
	for (int i = n; i > (n - k + 1); i--)
	{
		s = s * ChinhHop(i, k) * i;
	}
	return s;
}
