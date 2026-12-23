#include <iostream>
#include <cmath>
#include <iomanip>
#include "CHinhCau.h"
using namespace std;

// dung friend class CHinhCau de thay cho cac ham SetX ,SetY  , setZ cua CDiemKhongGian
// CDiem I se duoc khoi tao theo phuong thuc mac dinh va sau do duoc update lai gia tri
int main()
{
	CHinhCau c;
	CHinhCau c1(0, 0, 0 ,0); // tao Diem I (0,0 ,0) va R = 0;
	CHinhCau c2(c1);
	return 0;
}
