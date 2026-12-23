#include <iostream>
using namespace std;
#include <algorithm>
#include <string>
#include <cmath>

int n;
double diemDoAn;
double T[10000]; //luu trong so
double X[10000]; //lưu điểm
double dtb = 0;



double LamTron(double dtb) {
	return round(dtb * 10) / 10.0;

}

void Xuat() {
	for (int i = 0; i < n; i++)
	{
		cout << X[i] << " ";
	}
	cout << endl;
}

void Try(int i)
{
	for (double j = 0.25; j <= 10; j += 0.25) {
		if (dtb + j * T[i] < diemDoAn + 0.05) {
			X[i] = j; // gán điểm cho môn thứ i
			dtb += j * T[i]; // tính điểm trung bình
			if (i == n - 1)
			{
				if (LamTron(dtb) == diemDoAn)
					Xuat();
			}
			else {
				Try(i + 1);
			}
			//quay lui
			dtb -= j * T[i]; // quay lui
		}
	}
}

int main() {

	cin >> n;
	for (int i = 0; i < n; i++) {
		double x;
		cin >> x;
		T[i] = x;
	}
	cin >> diemDoAn;
	Try(0); // gọi hàm Try để tìm đáp án , 0 ở đây là chỉ số từ số 0

	return 0;
}