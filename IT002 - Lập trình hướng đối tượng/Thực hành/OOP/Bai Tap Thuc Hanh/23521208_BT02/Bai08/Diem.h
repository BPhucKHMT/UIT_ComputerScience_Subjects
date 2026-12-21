#pragma once
typedef class Diem DIEM;

class Diem
{
private:
	float x;
	float y;
public:
	void Nhap();
	void Xuat();
	float KhoangCach( DIEM);
	float getx();
	float gety();
	void setx(float x);
	void sety(float y);
};

