#include <iostream>
#include <cmath>
#include <iomanip>
#include "CDuongThang.h"
using namespace std;

int main()
{
	CDuongThang d;//phuong thuc thiet lap mac dinh
	CDuongThang d1(3, 2); //phuong thuc thiet lap khi biet day du thong tin
	CDuongThang d2(d1); //phuong thuc thiet lap sao chep thong tin tu doi tuong khac
	CDuongThang d3;
	d3 = d2;
	cout << "Phuong trinh duong thang d3 la: " << d3;
	return 0;
}