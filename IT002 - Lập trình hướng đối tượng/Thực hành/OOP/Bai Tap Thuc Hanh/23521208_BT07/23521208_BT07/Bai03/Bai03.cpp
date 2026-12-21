#include <iostream>
#include <cmath>
#include <iomanip>
#include "CDiem.h"
using namespace std;

int main()
{

	CDiem a(4, 4);
	CDiem b(3, 4);
	//cin >>a; cin >>b;
	cout << "Toa do diem a la " << a;
	cout << "toa do diem b la " << b;
	if (a < b)
		cout << "Diem a gan goc toa do hon diem b " << endl;
	if (a > b)
		cout << "Diem a xa goc toa do hon diem b " << endl;
	if (a == b)
		cout << "Diem a co khoang cach toi goc toa do ngang diem b " << endl;
	if(a >= b)
		cout << "Diem a co khoang cach toi goc toa do lon hon hoac bang diem b " << endl;
	if(a <= b)
		cout << "Diem a co khoang cach toi goc toa do nho hon hoac bang diem b " << endl;
	if(a!=b)
		cout << "Diem a co khoang cach toi goc toa do khac diem b " << endl;
		return 0;
}
