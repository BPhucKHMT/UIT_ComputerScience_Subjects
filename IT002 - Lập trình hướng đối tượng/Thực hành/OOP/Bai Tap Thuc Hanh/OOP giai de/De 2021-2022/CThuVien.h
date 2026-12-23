#pragma once
#include "CSachGiaoKhoa.h"
#include "CSachThamKhao.h"
#include <map>

class CThuVien
{
private:
    int n;
    CSach* ds[100];
public:
    void Nhap();
    void Xuat();
    float TinhThanhTien();
    void HienThiSachItTienNhat();
    void SachCoThanhTienItNhat();   
    void Search(string Ten);
};



