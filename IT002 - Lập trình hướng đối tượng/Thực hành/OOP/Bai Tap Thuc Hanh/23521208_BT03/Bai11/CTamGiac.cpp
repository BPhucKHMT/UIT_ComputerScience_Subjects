#include "CTamGiac.h"
#include "CDiem.h"

istream& operator >> (istream& in, CTamGiac& t)
{
	cout << "Nhap diem a " << endl;
	in >> t.a;
	cout << "Nhap diem b" << endl;
	in >> t.b;
	cout << "Nhao diem c" << endl;
	in >> t.c;
	return in;
}

ostream& operator << (ostream& out, CTamGiac t)
{
	cout << "Diem A: ";
	out << t.a;
	cout << "Diem B: ";
	out << t.b;
	cout << "Diem C: ";
	out << t.c;
	return out;
}