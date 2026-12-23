#include <iostream>
#include <cmath>
#include <iomanip>
#include "CHonSo.h"
using namespace std;

int main()
{
	CHonSo x; // phuong thuc thiet lap mac dinh
	CHonSo y(1, 2, 7); // phuong thuc thiet lap khi biet day du thong tin
	CHonSo z(y);// phuong thuc thiet lap sao chep tu doi tuong y
	CHonSo hs;
	hs = z; 
	cout << "Hon so hs la " << hs;
	return 0;
}
