#include "CThuVien.h"

int main()
{
	CThuVien m;
	m.Nhap();
	/*m.Xuat();
	cout << "Thanh tien thu vien phai tra cho cac loai sach la " << m.TinhThanhTien() << endl;
	m.SachCoThanhTienItNhat();*/
	cout << "Nhap ten sach can tim ";
	cin.ignore();
	string Ten;
	getline(cin, Ten);
	m.Search(Ten);
	return 0;
}