#include <iostream>
#include <cmath>
#include <iomanip>
#include "CDiemKhongGian.h"
using namespace std;

int main()
{

	CDiemKhongGian p1(1, 1, 1); // phuong thuc thiet lap khi biet day du thong tin
	CDiemKhongGian p2(3,4,5);
	//cin >>p1; cin>>p2;
	cout << "Toa do p1 la " << p1;
	cout << "Toa do p2 la " << p2;
	if (p1 == p2)
		cout << "2 diem trung nhau tren khong gian Oxyz";
	else
		cout << "2 diem khong trung nhau tren khong gian Oxyz";
	
	return 0;
}
