#include <iostream>
#include <cmath>
#include <iomanip>
#include "CHinhCau.h"
using namespace std;

// dung friend class CHinhCau de thay cho cac ham SetX ,SetY  , setZ cua CDiemKhongGian
// CDiem I se duoc khoi tao theo phuong thuc mac dinh va sau do duoc update lai gia tri
int main()
{
	CHinhCau c; //Phuong thuc thiet lap mac dinh
	CHinhCau c1(1, 2, 3 ,4); // tao Diem I (1,2 ,3) va R = 4;
	CHinhCau c2(c1); // tao CHinhCau c2 tu CHinhCau c1 || Phuong thuc thiet lap sao chep thong tin tu doi tuong khac
	CHinhCau c3;
	c3 = c2;
	cout << "Hinh cau c3 co " << c3;
	return 0;
}
