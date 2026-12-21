#include <iostream>
#include <cmath>
#include <iomanip>
#include "CDiem.h"
using namespace std;

int main()
{

	CDiem a(3, 4);
	CDiem b(3, 4);
	cout << "Toa do diem a la " << a;
	cout << "toa do diem b la " << b;
	if(a==b)
		cout << "Diem a trung voi diem b " << endl;
	else
		cout << "Diem a khong trung voi diem b " << endl;


	return 0;
}
