#include <iostream>
#include <cmath>
#include <iomanip>
#include "CDonThuc.h"
using namespace std;

int main()
{
	CDonThuc f1(10, 6);
	CDonThuc f2(10, 7); // Phuong thuc thiet lap khi biet day du thong tin
	//cin >>f1; cin >>f2;
	cout << "Don thuc f1 la " << f1;
	cout << "Don thuc f2 la " << f2;
	if(f1==f2)
		cout << "Don thuc f1 trung voi don thuc f2 " << endl;
	else
		cout << "Don thuc f1 khong trung voi don thuc f2 " << endl;
	return 0;
}
