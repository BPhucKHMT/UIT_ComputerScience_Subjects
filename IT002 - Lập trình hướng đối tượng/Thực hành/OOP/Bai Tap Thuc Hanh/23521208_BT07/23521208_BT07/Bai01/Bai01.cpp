#include <iostream>
#include <cmath>
#include <iomanip>
#include "CPhanSo.h"
using namespace std;

int main()
{
	CPhanSo x(2,3); // phuong thuc thiet lap khi biet day du thong tin
	CPhanSo y(3, 4); // phuong thuc thiet lap khi biet day du thong tin
	// cin >>x; cin>>y;
	cout << "Phan so x la " << x;
	cout << "Phan so y la " << y;
	if (x < y)
		cout << "Phan so x be hon phan so y " << endl;
	 if (x > y)
		cout << "Phan so x lon hon phan so y " << endl;
	 if(x ==y)
		cout << "Phan so x bang phan so y " << endl;
	 if (x <= y)
		cout << "Phan so x nho hon hoac bang phan so y " << endl;
	 if (x >= y)
		cout << "Phan so x lon hon hoac bang phan so y " << endl;
	 if (x != y)
		cout << "Phan so x khac phan so y " << endl;
		
	return 0;
}
