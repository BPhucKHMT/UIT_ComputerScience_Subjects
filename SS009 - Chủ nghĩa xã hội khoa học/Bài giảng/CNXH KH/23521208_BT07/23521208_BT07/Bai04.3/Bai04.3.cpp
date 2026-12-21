#include <iostream>
#include <cmath>
#include <iomanip>
#include "CThoiGian.h"
using namespace std;

int main()
{
	CThoiGian x(3, 40, 5);
	CThoiGian y(11, 6, 5); // Phuong thuc thiet lap khi biet day du thong tin
	//cin >>x; cin>>y;
	cout << "Thoi gian x hien tai la " << x;
	cout << "Thoi gian y hien tai la " << y;
	if(x==y )
		cout <<"Thoi gian x trung voi thoi gian y " << endl;
	else
		cout << "Thoi gian x va y la 2 thoi gian khac nhau " << endl;

	return 0;
}
