#include "CDuongTron.h"
#include "CDiem.h"


CDuongTron::CDuongTron() 
{
	r = 0;
	cout << "Phuong thuc thiet lap mac dinh cua CDuongTron " << endl;
}

CDuongTron::CDuongTron(float x , float y , float R) 
{
	I.x = x;
	I.y = y;
//	I = CDiem(x, y);
	r = R;
	cout << "Phuong thuc thiet lap khi biet day du thong tin cua CDuongTron " << endl;
}

CDuongTron::CDuongTron(const CDuongTron& P) 
{
	I.x = P.I.x;
	I.y = P.I.y;
	//I = CDiem(P.I);
	r = P.r;
	cout << "Phuong thuc thiet lap sao chep thong tin tu doi tuong khac cua CDuongTron  " << endl;
}

CDuongTron:: ~CDuongTron()
{
	cout << "Phuong thuc pha huy " << endl;
}