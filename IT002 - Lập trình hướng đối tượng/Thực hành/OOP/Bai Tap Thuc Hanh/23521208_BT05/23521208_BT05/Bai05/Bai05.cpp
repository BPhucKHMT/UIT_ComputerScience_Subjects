#include <iostream>
#include <cmath>
#include <iomanip>
#include "CSoPhuc.h"
using namespace std;

int main()
{
	CSoPhuc  x; // phuong thuc thiet lap mac dinh
	CSoPhuc y(1,3); // phuong thuc thiet lap khi biet day du thong tin
	CSoPhuc z(y); // phuong thuc thiet lap sao chep tu doi tuong y
	CSoPhuc t;
	t = z;
	cout << "So phuc t la " << t;
	return 0;
}
