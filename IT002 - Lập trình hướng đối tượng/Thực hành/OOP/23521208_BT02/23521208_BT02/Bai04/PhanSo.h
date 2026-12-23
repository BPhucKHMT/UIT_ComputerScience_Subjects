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
	void RutGon();
	PHANSO operator+ ( PHANSO);
	PHANSO operator- ( PHANSO);
	PHANSO operator* ( PHANSO);
	PHANSO operator/ ( PHANSO);
};

