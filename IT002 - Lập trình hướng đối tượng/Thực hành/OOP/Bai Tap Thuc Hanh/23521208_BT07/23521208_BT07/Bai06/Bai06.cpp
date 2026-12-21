#include <iostream>
#include <cmath>
#include <iomanip>
#include "CDuongTron.h"
using namespace std;

// bài này em nghĩ nên so sánh theo tiêu chí r vì em không thấy khái niệm diện tích của đường tròn
int main()
{
	CDuongTron c1(1, 2, 4); // tao Diem I (1,2) va R = 4;
	CDuongTron c2(1, 2, 5); // Tao Diem I (1,2) va R = 5;
	cout << "Duong tron c1 co " << c1 << endl;
	cout << "Duong tron c2 co " << c2 << endl;
	if (c1 > c2)
		cout << "Duong tron c1 co dien tich lon hon duong tron c2" << endl;
	if (c1 < c2)
		cout << "Duong tron c1 co dien tich  be hon duong tron c1" << endl;
	if(c1 ==c2)
		cout << "Duong tron c1  co dien tich bang duong tron c2" << endl;
	if(c1 >= c2)
		cout << "Duong tron c1 co dien tich lon hon hoac bang duong tron c2" << endl;
	if(c1 <= c2)
		cout << "Duong tron c1 co dien tich nho hon hoac bang duong tron c2" << endl;
	if(c1 != c2)
		cout << "Duong tron c1 co dien tich khac duong tron c2" << endl;

	
	return 0;
}
