#include <iostream>
#pragma once
#include "CDiem.h"
using namespace std;

class CDuongTron
{
private:
    CDiem I;
    float r;
public:
    CDuongTron();
    CDuongTron(float, float, float);
    CDuongTron(const CDuongTron&);

    friend istream& operator >> (istream& in, CDuongTron&);
    friend ostream& operator << (ostream& out, const CDuongTron&);

    bool operator==(const CDuongTron&);
    bool operator!=(const CDuongTron&);
    bool operator<(const CDuongTron&);
    bool operator<=(const CDuongTron&);
    bool operator>(const CDuongTron&);
    bool operator>=(const CDuongTron&);
    float DienTich() const ;
};


