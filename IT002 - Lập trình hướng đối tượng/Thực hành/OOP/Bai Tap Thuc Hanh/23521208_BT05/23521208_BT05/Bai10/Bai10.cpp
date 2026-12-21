#include <iostream>
#include <cmath>
#include <iomanip>
#include "CDuongTron.h"
using namespace std;

// dung friend class CDuongTron de thay cho cac ham SetX ,SetY cua CDiem
// CDiem I se duoc khoi tao theo phuong thuc mac dinh va sau do duoc update lai gia tri
int main()
{
	CDuongTron c; //Phuong thuc thiet lap mac dinh
	CDuongTron c1(1, 2, 4); // tao Diem I (1,2) va R = 4;
	CDuongTron c2( c1); // tao CDuongTron c2 tu CDuongTron c1
	CDuongTron c3;
	c3 = c2; 
	cout << "Duong tron c3 co " << c3;
	return 0;
}
