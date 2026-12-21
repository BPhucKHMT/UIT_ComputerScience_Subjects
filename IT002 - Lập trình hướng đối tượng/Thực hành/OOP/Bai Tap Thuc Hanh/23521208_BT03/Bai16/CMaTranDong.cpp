#include "CMaTranDong.h"

istream& operator >> (istream& in, CMaTranDong& b)
{
	cout << "Nhap gia tri hang m ";
	cin >> b.m;
	cout << "Nhap gia tri cot  n ";
	cin >> b.n;
	b.a = new int*[b.m];
	for (int i = 0; i < b.m; i++)
	{
		b.a[i] = new int[b.n];
		for (int j = 0; j < b.n; j++)
		{

			in >> b.a[i][j];
		}
	}
	return in;
}

ostream& operator << (ostream& out, CMaTranDong b)
{
	for (int i = 0; i < b.m; i++)
	{
		for (int j = 0; j < b.n; j++)
			out << b.a[i][j] << " ";    //out << *(*(b.a +i) + j) << " "; //out <<*(b.a[i]+j) <<" " ;
		cout << endl;
	}
	return out;
}