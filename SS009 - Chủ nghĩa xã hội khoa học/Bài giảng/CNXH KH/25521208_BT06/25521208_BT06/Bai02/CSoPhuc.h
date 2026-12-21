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

    friend  istream& operator >> (istream& in, CSoPhuc&);
    friend  ostream& operator << (ostream& out, CSoPhuc);

  CSoPhuc operator+ (CSoPhuc&);
  CSoPhuc operator- (CSoPhuc&);
  CSoPhuc operator* (CSoPhuc&);
  CSoPhuc operator/ (CSoPhuc&);

   CSoPhuc& operator+= (const CSoPhuc&);
   CSoPhuc& operator-= (const CSoPhuc&);
   CSoPhuc& operator*= (const CSoPhuc&);
   CSoPhuc& operator /= (const CSoPhuc&);

   CSoPhuc& operator++();
   CSoPhuc operator++(int);
   CSoPhuc& operator--();
   CSoPhuc operator--(int);

};

