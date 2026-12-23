#include "CDuongTron.h"
#include "CDiem.h"


CDuongTron::CDuongTron()
{
	r = 0;
}

CDuongTron::CDuongTron(float x, float y, float R)
{
	I = CDiem(x, y);
	r = R;
}

CDuongTron::CDuongTron(const CDuongTron& P)
{
	I = CDiem(P.I);
	r = P.r;

}

istream& operator >> (istream& in, CDuongTron& c)
{
	cout << "Nhap tam I " << endl;
	in >> c.I;
	cout << "Nhap ban kinh ";
	in >> c.r;
	return in;
}

ostream& operator << (ostream& out, const CDuongTron& c)
{
	cout << "\nTam I la ";
	cout << c.I;
	out << "Ban kinh la " << c.r << endl;
	return out;
}

float  CDuongTron::DienTich() const 
{
	return 3.14 * r * r;
}

bool CDuongTron::operator==(const CDuongTron& c)
{
    return  ((*this).DienTich() == c.DienTich());
}

bool CDuongTron::operator!=(const CDuongTron& c)
{
    return !(*this == c);
}

bool CDuongTron::operator<(const CDuongTron& c)
{
    return (*this).DienTich() < c.DienTich();
}

bool CDuongTron::operator<=(const CDuongTron& c)
{
    return ((*this).DienTich() <= c.DienTich());
}

bool CDuongTron::operator>(const CDuongTron& c)
{
	return ((*this).DienTich() > c.DienTich());
}

bool CDuongTron::operator>=(const CDuongTron& c)
{
	return ((*this).DienTich() >= c.DienTich());
}
