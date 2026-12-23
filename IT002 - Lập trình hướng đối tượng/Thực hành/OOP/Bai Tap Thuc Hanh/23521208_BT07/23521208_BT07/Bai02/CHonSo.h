#include <iostream>
#pragma once
using namespace std;

class CHonSo
{
private:
    int Nguyen;
    int Tu;
    int Mau;
public:
    CHonSo();
    CHonSo(int, int, int);
    CHonSo(const CHonSo&);

    friend istream& operator >> (istream& in, CHonSo&);
    friend ostream& operator << (ostream& out, CHonSo);

    friend double ChuanHoa( const CHonSo&);
    bool operator==(const  CHonSo&);
    bool operator!=(const CHonSo&);
    bool operator<(const CHonSo&);
    bool operator>(const CHonSo&);
    bool operator<=(const CHonSo&);
    bool operator>=(const CHonSo&);
};

