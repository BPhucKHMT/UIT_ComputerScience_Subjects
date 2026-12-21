#include "CDuongTron.h"
#include "CDiem.h"


CDuongTron::CDuongTron() 
{
	r = 0;
}

CDuongTron::CDuongTron(float x , float y , float R) 
{
	I.x = x;
	I.y = y;
//	I = CDiem(x, y);
	r = R;
}

CDuongTron::CDuongTron(const CDuongTron& P) 
{
	I.x = P.I.x;
	I.y = P.I.y;
	//I = CDiem(P.I);
	r = P.r;

}

ostream& operator << (ostream& out, CDuongTron c)
{
	cout << "\nTam I la ";
	cout << c.I;
	out << "\nBan kinh la " << c.r << endl;
	return out;
}

CDuongTron& CDuongTron::operator=(const CDuongTron& P)
{
	I.x = P.I.x;
	I.y = P.I.y;
	r = P.r;
	cout << "Phuong thuc gan thong tin tu doi tuong khac vao doi tuong hien tai" << endl;
	return *this;
}