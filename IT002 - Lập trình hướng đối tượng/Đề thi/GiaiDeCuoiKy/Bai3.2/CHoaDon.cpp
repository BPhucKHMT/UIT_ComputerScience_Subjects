#include "CHoaDon.h"

void CHoaDon::Nhap()
{
	cout << "Nhap ma hoa don ";
	getline(cin, MaHoaDon);
	cout << "Nhap thong tin khach hang " << endl;
	KhachHang.Nhap();
	cout << "Nhap ngay tao hoa don ";
	getline(cin, NgayHoaDon);
	cout << "Nhap so san pham ";
	cin >> n;
	int loai;
	for (int i = 0; i < n; i++)
	{
		cout << "Nhap loai san pham (0.Tranh Anh , 1.CD Am Nhac)";
		cin >> loai;
		cin.ignore();
		if (loai == 0)
			ds[i] = new CTranhAnh;
		else if (loai == 1)
			ds[i] = new CCD;
		ds[i]->Nhap();
	}
}


void CHoaDon::Xuat()
{
	cout << "\nMa hoa don " << MaHoaDon << endl;
	cout << "Thong tin khach hang: " << endl;
	KhachHang.Xuat();
	cout << "Ngay tao hoa don " << NgayHoaDon << endl;
	cout << "Thong tin cac san pham trong hoa don: " << endl;
	for (int i = 0; i < n; i++)
	{
		ds[i]->Xuat();
	}

}

float CHoaDon::TinhTien()
{
	float sum = 0;
	for (int i = 0; i < n; i++)
	{
		sum += ds[i]->TinhTien();
	}
	return sum;
}

