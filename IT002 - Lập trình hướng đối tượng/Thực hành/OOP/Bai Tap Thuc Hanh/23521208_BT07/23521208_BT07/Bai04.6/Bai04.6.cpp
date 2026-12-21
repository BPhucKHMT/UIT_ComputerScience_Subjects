#include <iostream>
#include <cmath>
#include <iomanip>
#include "CDuongThang.h"
using namespace std;

int main()
{
	CDuongThang d1(3, 2); //phuong thuc thiet lap khi biet day du thong tin
	CDuongThang d2(4,5); 
	// cin>>d1; cin>>d2;
	cout << "Phuong trinh duong thang d1 la: " << d1;
	cout << "Phuong trinh duong thang d2 la " << d2;
	if (d1 == d2)
		cout << "Hai duong thang trung nhau " << endl;
	else
		cout << "Hai duong thang khong trung nhau " << endl;
	return 0;
}