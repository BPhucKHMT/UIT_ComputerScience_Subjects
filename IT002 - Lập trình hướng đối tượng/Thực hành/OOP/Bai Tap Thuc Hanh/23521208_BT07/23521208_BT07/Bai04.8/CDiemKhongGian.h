#include <iostream>
#pragma once
using namespace std;


class CDiemKhongGian
{
private:
    float x;
    float y;
    float z;

public:
    CDiemKhongGian();
    CDiemKhongGian(float, float, float);
    CDiemKhongGian(const CDiemKhongGian&);

    friend istream& operator >> (istream& in, CDiemKhongGian&);
    friend ostream& operator << (ostream& out, CDiemKhongGian);

    bool operator ==(const CDiemKhongGian&);
    bool operator !=(const CDiemKhongGian&);
};
