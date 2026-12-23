#include <iostream>
#pragma once
using namespace std;

class CPhanSo
{
private:
    int tu;
    int mau;
public:
    CPhanSo();
    CPhanSo(int, int);
    CPhanSo(const CPhanSo&);

    friend istream& operator >> (istream& in, CPhanSo&);
    friend ostream& operator << (ostream& out, CPhanSo);
  
    bool operator==(const CPhanSo& ) ;
    bool operator!=(const CPhanSo& ) ;
    bool operator<(const CPhanSo& ) ;
    bool operator<=(const CPhanSo& ) ;
    bool operator>(const CPhanSo& );
    bool operator>=(const CPhanSo& ) ;
};

