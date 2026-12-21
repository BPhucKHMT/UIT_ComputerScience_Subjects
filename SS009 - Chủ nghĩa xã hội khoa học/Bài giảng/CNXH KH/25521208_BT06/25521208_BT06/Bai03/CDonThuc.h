#include <iostream>
#pragma once
using namespace std;

class CDonThuc
{
private:
    float a;
    int n;
public:
    CDonThuc();
    CDonThuc(float, int);
    CDonThuc(const CDonThuc&);

    friend istream& operator >> (istream& in, CDonThuc& x);
    friend ostream& operator<<(ostream& out, const CDonThuc& x);

   CDonThuc operator*(CDonThuc &);
   CDonThuc operator/(CDonThuc &);

    CDonThuc& operator *= (const CDonThuc&);
    CDonThuc& operator /= (const CDonThuc&);
};

