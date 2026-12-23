#include <iostream>
#include <cmath>
#include <iomanip>
#include "CDonThuc.h"
using namespace std;

int main()
{
	CDonThuc f; // Phuong thuc thiet lap mac dinh
	CDonThuc f1(10, 7); // Phuong thuc thiet lap khi biet day du thong tin
	CDonThuc f2(f1);//	Phuong thuc thiet lap sao chep thong tin tu doi tuong khac
	CDonThuc f3;
	f3 = f2;
	cout << "Don thuc f3 la " << f3;
	return 0;
}
