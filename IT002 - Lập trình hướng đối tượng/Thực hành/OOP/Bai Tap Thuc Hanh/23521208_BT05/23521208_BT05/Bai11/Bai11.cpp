#include <iostream>
#include <cmath>
#include <iomanip>
#include "CTamGiac.h"
using namespace std;

int main()
{
	CTamGiac t; // tao A(0,0) , B(0,0) , C(0,0)
	CTamGiac t1(1, 2, 3, 4, 5, 6); // tao A(1,2) , B(3,4) , C(5,6)
	CTamGiac t2(t1); // tao CTamGiac t2 tu CTamGiac t1 || Phuong thuc thiet lap sao chep thong tin tu doi tuong khac
	CTamGiac t3;
	t3 = t2;
	cout << "Tam giac t3 co toa do 3 diem lan luot la " << t3;
	return 0;
}
