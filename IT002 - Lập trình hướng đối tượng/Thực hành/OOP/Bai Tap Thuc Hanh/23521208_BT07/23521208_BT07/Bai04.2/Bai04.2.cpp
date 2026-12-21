#include <iostream>
#include <cmath>
#include <iomanip>
#include "CNgay.h"
using namespace std;

int main()
{
	CNgay x(1,5,2024);
	CNgay y(30, 4, 2024);
	cout << "Ngay x la " << x;
	cout << "Ngay y la " << y;
	if(x==y)
		cout <<"Ngay x trung voi ngay y " << endl;
	else
		cout << "Ngay x va y la 2 ngay khac nhau " << endl;
	return 0;
}
