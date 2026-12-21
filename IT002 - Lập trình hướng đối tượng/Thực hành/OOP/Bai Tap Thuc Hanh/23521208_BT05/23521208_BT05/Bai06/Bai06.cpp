#include <iostream>
#include <cmath>
#include <iomanip>
#include "CNgay.h"
using namespace std;

int main()
{
	CNgay x;
	CNgay y (30,4,2024);
	CNgay z(y);
	CNgay t;
	t = z;
	cout << "Ngay t la " << t;
	return 0;
}
