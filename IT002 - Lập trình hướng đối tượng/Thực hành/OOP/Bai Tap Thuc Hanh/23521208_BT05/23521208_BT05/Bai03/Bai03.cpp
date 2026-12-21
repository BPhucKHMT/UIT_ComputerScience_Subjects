#include <iostream>
#include <cmath>
#include <iomanip>
#include "CPhanSo.h"
using namespace std;

int main()
{
	CPhanSo x; // phuong thuc thiet lap mac dinh
	CPhanSo y(0, 1); // phuong thuc thiet lap khi biet day du thong tin
	CPhanSo z(y); // phuong thuc thiet lap sao chep tu doi tuong y
	CPhanSo ps;
	ps = z;
	cout << "Phan so ps co " <<"\n"<< ps;

	return 0;
}
