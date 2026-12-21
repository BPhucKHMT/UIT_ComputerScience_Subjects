#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>

using namespace std;
float Tong(int n);

int main()
{
	int n;
	cin >> n;
	cout << "Tong la " << Tong(n);
}
float Tong(int n)
{
	if (n == 0)
		return 0;
	float T = (Tong(n - 1));
	return T + ((float)1 / (sqrt(n) + sqrt(n + 1)));
}
