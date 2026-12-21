#pragma once
typedef class PhanSo PHANSO;
class PhanSo
{
private:
	int tu;
	int mau;
public:
	void Nhap();
	void Xuat();
	PHANSO TimPhanSoLonNhat(PHANSO x , PHANSO y);
};

