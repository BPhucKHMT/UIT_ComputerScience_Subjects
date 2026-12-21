#include <iostream>
#include "CDaThuc.h"
using namespace std;

int main()
{
	CDaThuc F1;
	CDaThuc F2;

	cout << "Nhap da thuc thu 1: " << endl;
	cin >> F1;
	cout<<"Da thuc F1 thu 1 la: "<<F1<<endl; 

	cout << endl;

	cout << "Nhap da thuc thu 2: " << endl;
	cin >> F2;
	cout << "Da thuc F2 thu 2 la: " << F2 << endl;

	cout << endl;

	cout << "Tong cua hai da thuc  F1 + F2 = " << F1 + F2 << endl;
	cout << "Hieu cua hai da thuc  F1 - F2 = " << F1 - F2 << endl;
	cout << "Tich cua hai da thuc  F1 * F2 = " << F1 * F2 << endl;
	cout << "Thuong cua hai da thuc F1 / F2 = " << F1 / F2 << endl;

	cout << endl;

	CDaThuc temp = F1; // Tránh để F1 thay đổi
	cout << "Ket qua cua  F1 += F2 la " << (F1 += F2) << endl;
	F1 = temp;

	cout << "Ket qua cua  F1 -= F2 la " << (F1 -= F2) << endl;
	F1 = temp;

	cout << "Ket qua cua  F1 *= F2 la " << (F1 *= F2) << endl;
	F1 = temp;

	cout <<"Ket qua cua  F1 /= F2 la " << (F1 /= F2) << endl;
	F1 = temp;

	return 0;
}