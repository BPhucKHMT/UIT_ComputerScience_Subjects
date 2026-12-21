#include <iostream>
#include <cmath>
#include <iomanip>
#include "CHinhCau.h"
using namespace std;

int main()
{
	CHinhCau c1(1, 2, 3, 4); // tao Diem I (1,2 ,3) va ban kinh r = 4
	CHinhCau c2(2,3,5,8); // Tao Diem I ( 2,3,5) va ban kinh r = 8 

	cout << "Hinh cau c1 co " << c1 << endl;
	cout << "Hinh cau c2 co " << c2 << endl;
	if (c1 == c2)
		cout << "Hai hinh cau trung nhau " << endl;
	else
		cout << "Hai hinh cau khong trung nhau " << endl;
	return 0;
}
