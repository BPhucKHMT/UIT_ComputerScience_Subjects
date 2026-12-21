#include <iostream>
#include <cmath>
#include <iomanip>
#include "CThoiGian.h"
using namespace std;

int main()
{
	CThoiGian x; // Phuong thuc thiet lap mac dinh
	CThoiGian y(11, 6,5 ); // Phuong thuc thiet lap khi biet day du thong tin
	CThoiGian z(y); //	Phuong thuc thiet lap sao chep thong tin tu doi tuong khac
	CThoiGian t;
	t = z;
	cout << "Thoi gian t hien tai la " << t << endl;
	return 0;
}
