#include "CSoHong.h"


void CSoHong::Nhap()
{
	cout << "Nhap so giay chung nhan ";
	getline(cin, SoGiayChungNhan);
	cout << "Nhap nguoi so huu " << endl;
	Nguoi.Nhap();
	cout << "Nhap so thua dat " << endl;
	cin >> SoThuaDat;
	cout << "Nhap so to ban do " << endl;
	cin >> SoBanDo;
	cin.ignore();
	cout << "Nhap dia chi thua dat ";
	getline(cin, DiaChiDat);
	cout << "Nhap ngay cap ";
	NgayCap.Nhap();
	cout << "Nhap dien tich ";
	cin >> DienTich;
	cout << "Nhap don gia thue ";
	cin >> DonGiaThue;
}

void CSoHong::Xuat()
{
	cout << "So giay chung nhan ";
	cout << SoGiayChungNhan;
	cout << "Nguoi so huu " << endl;
	Nguoi.Xuat();
	cout << "So thua dat " << endl;
	cout << SoThuaDat;
	cout << "So to ban do " << endl;
	cout << SoBanDo;
	cout << "Dia chi thua dat ";
	getline(cin, DiaChiDat);
	cout << "Nhap ngay cap ";
	cout << NgayCap
	cout << "Dien tich ";
	cout << DienTich;
	cout << "Nhap don gia thue ";
	cin >> DonGiaThue;
}