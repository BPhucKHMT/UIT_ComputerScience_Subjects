#include <iostream>
#include <cmath>
#include <iomanip>
#include "CSoPhuc.h"
using namespace std;

int main()
{
	CSoPhuc x;
	CSoPhuc y;
	cout << "Nhap so phuc thu 1 ";
	cin >> x;
	cout << "Nhap so phuc thu 2 ";
	cin >> y;

	cout << endl;
	cout << "So phuc x thu 1 la " << x ;
	cout <<"So phuc y thu 2 la " << y << endl;

	cout << "x+y = " << x + y << endl;
	cout << "x-y = " << x - y << endl;
	cout << "x*y = " << x * y << endl;
	cout << "x/y = " << x / y << endl;

	CSoPhuc temp;

	temp = x;

	cout << "x+=y = " << (x += y) << endl;
	x = temp;

	cout << "x-=y = " << (x -= y) << endl;
	x = temp;

	cout << "x*=y = " << (x *= y) << endl;
	x = temp;

	cout << "x/=y = " << (x /= y) << endl;
	x = temp;

	cout << "x++ = " << x++ << endl;
	x = temp;

	cout << "++x = " << ++x << endl;
	x = temp;

	cout << "x-- = " << x-- << endl;
	x = temp;

	cout << "--x = " << --x << endl;
	return 0;
}
