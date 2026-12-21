#pragma once
typedef class SoPhuc SOPHUC;
class SoPhuc
{
private:
	float thuc;
	float ao;
public:
	void Nhap();
	void Xuat();
	SOPHUC operator+ (SOPHUC);
	SOPHUC operator- (SOPHUC);
	SOPHUC operator* (SOPHUC);
	SOPHUC operator/ (SOPHUC);
};

