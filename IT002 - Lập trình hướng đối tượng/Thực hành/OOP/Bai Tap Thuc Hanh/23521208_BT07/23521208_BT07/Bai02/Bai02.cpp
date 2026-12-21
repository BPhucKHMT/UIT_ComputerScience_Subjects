#include <iostream>
#include <cmath>
#include <iomanip>
#include "CHonSo.h"
using namespace std;

int main()
{
	//CHonSo x; cin>>x;
	//CHonSo y ; cin>>y;
	CHonSo x(2, 3, 5);
	CHonSo y(2, 2, 3); // phuong thuc thiet lap khi biet day du thong tin
	cout << "Hon so x la " << x;
	cout << "Hon so y la " << y;
	if (x < y)
		cout << "Hon so x be hon hon so y " << endl;
	if (x > y)
		cout << "Hon so x lon hon hon so y " << endl;
	 if (x == y)
		cout << "Hon so x bang hon so y " << endl;
	 if (x >= y)
		 cout << "Hon so x lon hon hoac bang hon so y " << endl;
	 if (x <= y)
		 cout << "Hon so x nho hon hoac bang hon so y " << endl;
	 if (x != y)
		 cout << "Hon so x khac hon so y " << endl;
	return 0;
}
