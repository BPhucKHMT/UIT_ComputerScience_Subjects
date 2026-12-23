#include <iostream>
#include <cmath>
#include <iomanip>
#include "CSoPhuc.h"
using namespace std;

int main(){

	CSoPhuc z1(3, 4);
	CSoPhuc z2(2, 3); // phuong thuc thiet lap khi biet day du thong tin
	cout << "So phuc z1 la " << z1;
	cout << "So phuc z2 la " << z2;
	if (z1 > z2)
		cout << "So phuc z1 lon hon so phuc z2 " << endl;
	if (z1 < z2)
		cout << "So phuc z1 be hon so phuc  z2 " << endl;
	if(z1==z2)
		cout << "So phuc z1 bang so phuc z2 " << endl;
	if(z1 >= z2)
		cout<<"So phuc z1 lon hon hoac bang so phuc z2"<<endl;
	if(z1 <= z2)
		cout<<"So phuc z1 nho hon hoac bang so phuc z2"<<endl;
	if(z1 != z2)
		cout<<"So phuc z1 khac so phuc z2"<<endl;
	return 0;
}
