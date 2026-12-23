#include <iostream>
#include <cmath>
#pragma once
using namespace std;

class CDiem
{
private:
    float x;
    float y;
public:
    CDiem();
    CDiem(float, float);
    CDiem(const CDiem&);

    friend istream& operator >> (istream& in, CDiem&);
    friend ostream& operator << (ostream& out, const  CDiem&);

    bool operator==(const CDiem&);
    bool operator!=(const CDiem&);
};

