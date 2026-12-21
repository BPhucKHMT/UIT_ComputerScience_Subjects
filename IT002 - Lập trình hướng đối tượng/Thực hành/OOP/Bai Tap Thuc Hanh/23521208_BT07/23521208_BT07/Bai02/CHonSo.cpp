#include "CHonSo.h"

CHonSo::CHonSo()
{
    Nguyen = 0;
    Tu = 0;
    Mau = 1;
}

CHonSo::CHonSo( int N ,int T, int M)
{
    Nguyen = N;
    Tu = T;
    Mau = M;
}

CHonSo::CHonSo(const CHonSo& x)
{
    Nguyen = x.Nguyen;
    Tu = x.Tu;
    Mau = x.Mau;
}

istream& operator >> (istream& in, CHonSo& x) {
    cout << "Nhap phan nguyen:";
    in >> x.Nguyen;
    cout << "Nhap Tu:";
    in >> x.Tu;
    cout << "Nhap Mau:";
    in >> x.Mau;
    return in;

}

ostream& operator << (ostream& out, CHonSo x)
{
    out << x.Nguyen << "(" << x.Tu << "/" << x.Mau << ")";
    out << endl;
    return out;
}


double ChuanHoa( const CHonSo& x)
{
	return x.Nguyen + (double)x.Tu / x.Mau;
}

bool CHonSo::operator==( const CHonSo& x) 
{
    double thisValue = ChuanHoa(*this);
    double  xValue = ChuanHoa(x);
    return thisValue == xValue;
}

bool CHonSo::operator!=(const CHonSo& x) 
{
    double thisValue = ChuanHoa(*this);
    double xValue = ChuanHoa(x);
    return thisValue != xValue;
}

bool CHonSo::operator<(const CHonSo& x) 
{
    double thisValue = ChuanHoa(*this);
    double xValue = ChuanHoa(x);
    return thisValue < xValue;
}

bool CHonSo::operator>(const CHonSo& x) 
{
    double thisValue = ChuanHoa(*this);
    double xValue = ChuanHoa(x);
    return thisValue > xValue;
}

bool CHonSo::operator<=(const CHonSo& x) 
{
    double thisValue = ChuanHoa(*this);
    double xValue = ChuanHoa(x);
    return thisValue <= xValue;
}

bool CHonSo::operator>=(const CHonSo& x) 
{
    double thisValue = ChuanHoa(*this);
    double xValue = ChuanHoa(x);
    return thisValue >= xValue;
}
