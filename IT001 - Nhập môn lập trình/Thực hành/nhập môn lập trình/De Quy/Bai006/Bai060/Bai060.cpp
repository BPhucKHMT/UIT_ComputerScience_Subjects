#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>

using namespace std;
int Binary_Search(int[], int  , int  , int );
int main()
{
	int a[100];

	int n;
	cout << "Nhap so phan tu ";
	cin >> n;
	for (int i = 0; i < n; i++)
	{
		cout << "Nhap a[" << i << "] " << endl;
		cin >> a[i];
	}
	int x;
	cout << "Nhap gia tri x muon tim kiem ";
	cin >> x;
	int left = 0;
	int right = n - 1;
	cout << "Vi tri phan tu x trong mang la "<< Binary_Search(a,left , right , x);
	
	
	
	return 0;
}

int Binary_Search(int a[], int l ,int r , int x)
{
	if (l > r)
		return -1;
	int m = (l + r) / 2;
	if (a[m] == x)
		return m;
	else if (a[m] < x)
		Binary_Search(a, m + 1, r, x);
	else 
		Binary_Search(a, l, m - 1, x);
	
	

}