#include <iostream>
#include <cmath>
#include <iomanip>
#include "CDonThuc.h"
using namespace std;

int main()
{
	CDonThuc f1;
	CDonThuc f2;

	cout << "Nhap don thuc f1 thu 1 ";
	cin >>f1;
	cout << "Nhap don thuc f2 thu 2 ";
	cin >>f2;

	cout << endl;
	cout << "Don thuc f1 la " << f1;
	cout << "Don thuc f2 la " << f2 << endl;

	cout << "f1 * f2 = " << f1 * f2 << endl;
	cout <<"f1 / f2 = " << f1 / f2 << endl;

	CDonThuc temp = f1; // tránh giá trị f1 thay đổi khi thực hiện phép *= , /=

	cout << "f1 *= f2  duoc don thuc la " << (f1 *= f2) << endl;
	f1 = temp;

	cout << "f1 /=  f2 duoc don thuc la  " << (f1 /= f2 )<< endl;
	f1 = temp;
	return 0;
}
