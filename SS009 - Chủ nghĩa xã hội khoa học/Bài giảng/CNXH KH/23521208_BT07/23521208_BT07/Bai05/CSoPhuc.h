#include <iostream>
#pragma once
using namespace std;

class CSoPhuc
{
private:
    float thuc;
    float ao;
public:
    CSoPhuc();
    CSoPhuc(float, float);
    CSoPhuc(const CSoPhuc&);

    friend istream& operator >> (istream& in, CSoPhuc&);
    friend ostream& operator << (ostream& out, CSoPhuc);
    
    friend double Modul(const CSoPhuc&);
    bool operator==(const CSoPhuc& other) const;
    bool operator!=(const CSoPhuc& other) const;
    bool operator<(const CSoPhuc& other) const;
    bool operator<=(const CSoPhuc& other) const;
    bool operator>(const CSoPhuc& other) const;
    bool operator>=(const CSoPhuc& other) const;
};

