
#include <iomanip>
#include <iostream>
#include <stdio.h>
#include <vector>
#include <string>
using namespace std;

class SinhVien {
private:
	string MaSV;
    string HoTen;
    string NgaySinh;
    string GioiTinh;
    float DiemToan, DiemLy, DiemHoa, DTB;
	static int dem;
public:
	SinhVien();
	void Nhap()
	{
		getline(cin, HoTen);
		getline(cin, NgaySinh);
	}
	friend void Nhap( SinhVien&);
	string getMASV()
	{
		return this->MaSV;
	}
	friend void Xuat(SinhVien);
};

#include <cmath>
class GiaoVien :SinhVien
{
private : 
	string Khoa;
public:
	void Nhap()
	{
		SinhVien::Nhap();
		getline(cin, Khoa);
	}
	void Xuat()
	{
		cout << SinhVien::getMASV();
	}
};
typedef SinhVien SINHVIEN;
int SinhVien::dem = 0;
SinhVien::SinhVien()
{
	dem++;
	this->MaSV = "SV" + string(3 - to_string(dem).length(), '0') + to_string(dem);
}
void Nhap (SINHVIEN& x)
{
	
	cout << "Nhap ho ten "; getline(cin, x.HoTen);
	cout << "Nhap ngay sinh  "; getline(cin, x.NgaySinh);
	cin >> x.GioiTinh;
	cin >> x.DiemToan;
	cin >> x.DiemLy;
	cin >> x.DiemHoa;
	x.DTB = (x.DiemToan + x.DiemLy + x.DiemHoa) / 3;
}
void Xuat(SINHVIEN x) {
	cout << x.MaSV << '\t';
	cout << x.HoTen << '\t';
	cout << x.NgaySinh << '\t';
	cout << x.GioiTinh << '\t';
	cout << x.DiemToan << '\t';
	cout << x.DiemLy << '\t';
	cout << x.DiemHoa << '\t';
	cout << roundf(x.DTB * 100) / 100;
	cout << endl;
}

int main() {
	SINHVIEN x;
	Nhap(x);
	Xuat(x);
	GiaoVien y;
	y.Nhap();
	y.Xuat();
	
	return 0;
}
