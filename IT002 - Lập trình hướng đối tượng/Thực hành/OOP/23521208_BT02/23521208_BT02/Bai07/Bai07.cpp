#include <iostream>
#include <cmath>
#include <iomanip>
#include "Ngay.h"
using namespace std;

int main()
{
	NGAY x;
	x.Nhap();
	NGAY temp = x.NgayTruocDo();
	cout << "Ngay truoc do  la ngay ";
	temp.Xuat();
	return 0;

}
