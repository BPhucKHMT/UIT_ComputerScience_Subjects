#include <iostream>
#include "CMachDien.h"
#include "CMachNoiTiep.h"
#include "CMachSongSong.h"
#include "CDienTro.h"

using namespace std;

int main()
{
    CMachDien* a = nullptr; 
    int loai;
    cout <<"Nhap loai mach dien (0: Noi tiep , 1: Song song , 2: Dien tro): ";
    cin >> loai;
    switch (loai)
    {
        case 0: a = new CMachNoiTiep; break;
        case 1: a = new CMachSongSong; break;
        case 2: a = new CDienTro; break;
    }
    a->Nhap();
    cout << "Mach dien ban dau: " << endl;
    a->Xuat();

    float kq = a->TinhDienTro();
    cout << "Tong dien tro mach dien la: ";
    cout << kq;

    delete a;

    return 0;
}