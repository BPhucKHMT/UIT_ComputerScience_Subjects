#include <iostream>
#include <cmath>
#include <iomanip>
#include "CTamGiac.h"
using namespace std;

int main()
{
	CTamGiac t1(1, 2, 3, 4, 5, 6); // tao A(1,2) , B(3,4) , C(5,6)
	CTamGiac t2(3,2,3,4,5,7);  // tao A(3, 2), B(3, 4), C(5, 7)
	//cin>>t1; cin>>t2;
	cout << "Tam giac t1 co toa do 3 diem lan luot la " << t1;
	cout << "Tam giac t2 co toa do 3 diem lan luot la " << t2;
	if (t1 == t2)
		cout << "Hai tam giac trung nhau " << endl;
	else
		cout << "Hai tam giac khong trung nhau " << endl;
	return 0;
}
