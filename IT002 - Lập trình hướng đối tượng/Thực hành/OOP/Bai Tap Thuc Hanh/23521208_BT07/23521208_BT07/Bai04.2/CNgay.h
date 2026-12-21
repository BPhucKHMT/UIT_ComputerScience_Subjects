#include <iostream>
#pragma once
using namespace std;
class CNgay
{
private:
    int ngay;
    int thang;
    int nam;
public:
    CNgay();
    CNgay(int, int, int);
    CNgay(const CNgay&);

    friend istream& operator >> (istream& in, CNgay&);
    friend ostream& operator << (ostream& out, CNgay);

    bool operator==(const CNgay&);
    bool operator!=(const CNgay&);
};
