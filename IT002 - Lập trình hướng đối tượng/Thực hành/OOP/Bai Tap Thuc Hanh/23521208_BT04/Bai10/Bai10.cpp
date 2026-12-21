#include <iostream>
#include <cmath>
#include <iomanip>
#include "CDuongTron.h"
using namespace std;

// dung friend class CDuongTron de thay cho cac ham SetX ,SetY cua CDiem
// CDiem I se duoc khoi tao theo phuong thuc mac dinh va sau do duoc update lai gia tri
int main()
{
	CDuongTron c;
	CDuongTron c1(0, 0, 0); // tao Diem I (0,0) va R = 0;
	CDuongTron c2( c1);
	return 0;
}
