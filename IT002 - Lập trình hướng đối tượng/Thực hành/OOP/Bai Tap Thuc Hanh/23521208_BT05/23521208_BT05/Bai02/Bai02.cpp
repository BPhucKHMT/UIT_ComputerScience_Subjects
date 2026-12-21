#include <iostream>
#include <cmath>
#include <iomanip>
#include "CDiemKhongGian.h"
using namespace std;

int main()
{
	CDiemKhongGian p; // phuong thuc thiet lap mac dinh
	CDiemKhongGian p1(1, 1, 1); // phuong thuc thiet lap khi biet day du thong tin
	CDiemKhongGian p2(p1); // phuong thuc thiet lap sao chep tu doi tuong p1
	CDiemKhongGian p3;
	p3 = p2;
	cout << "Toa do diem p3 la " << p3;
	return 0;
}
