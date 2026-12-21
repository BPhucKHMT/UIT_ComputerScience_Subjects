#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>
#include <set>
#include <algorithm>
using namespace std;
#include <vector>
class MyArray {
private:
	int n;
	int *value;
public:
	MyArray();
	MyArray(int x, int y, int z);
	friend istream& operator >> (istream& in , MyArray&);
	friend ostream& operator << (ostream& out , MyArray&);
	friend MyArray operator+ (MyArray&, MyArray&);
	~MyArray();
};
MyArray::MyArray()
{
	cout << "COntructor " << this << endl;
	return;
}
MyArray::~MyArray()
{
	cout << "destructor " << this << endl;
	delete[] value;
}

MyArray::MyArray(int x, int y, int z)
{
	cout << "COntructor " << this << endl;
	 n = 3;
	value = new int[n];
	value[0] = x;
	value[1] = y;
	value[2] = z;
	
	
}
//MyArray::MyArray(int n)
//{
//	value = new int[n];
//}
bool BinarySearch( int x ,int n,  int left  , int right , int a[])
{
	if (left > right)
		return 0;
	int mid = (left + right) / 2;
	
	if (a[mid] == x)
		return 1;
	else if (x<a[mid])
	{
		return BinarySearch(x,n, left, mid-1, a);
	}
	else if (a[mid] <x)
	{
		return BinarySearch(x, n, mid + 1, right, a);
	}
}
void Merge(int a[], int l, int m, int r)
{
	vector <int > x (a + l, a + m+1);
	vector <int > y   (a + 1 + m , a + r+1);
	int i = 0, j = 0;
	while (i < x.size() && j < y.size())
	{
		if (x[i] < y[j])
			a[l++] = x[i++];
		else
			a[l++] = y[j++];
	}
	while (i < x.size())
		a[l++] = x[i++];
	while (j < y.size())
		a[l++] = y[j++];
	
}
void MergeSort(int a[], int n , int l , int r)
{
	if (l >= r)
		return;
	int m = (l + r) / 2;
	MergeSort(a, n, l, m);
	MergeSort(a, n, m + 1, r);
	Merge(a, l, m, r);
}
//void Heapify(int a[], int n, int i)
//{
//	int largest = i;
//	int left = 2 * i + 1;
//	int right = 2 * i + 2;
//	if ( left < n and a[left] > a[largest])
//		largest = left;
//	 if (right < n and a[right] > a[largest])
//		largest = right;
//	if (largest != i) {
//		swap(a[largest], value[i]);
//		Heapify(a, n, largest);
//	}
//}

//void Heapsort(int a[], int n)
//{
//	for (int i = n / 2 - 1; i >= 0; i--)
//	{
//		Heapify(a, n, i);
//	}
//	for (int i = n - 1; i >= 0; i--)
//	{
//		swap(a[0], value[i]);
//		Heapify(a, i, 0);
//	}
//}
//
//void mergeSortedArrays(int arr[], int n, int m) {
//	int i = n - 1;  // Ch? m?c cu?i c?a m?ng arr1
//	int j = m - 1;  // Ch? m?c cu?i c?a m?ng arr2
//	int k = n + m - 1;  // Ch? m?c cu?i c?a m?ng ?ã g?p
//
//	while (i >= 0 && j >= 0) {
//		if (arr[i] > arr[j]) {
//			arr[k] = arr[i];
//			i--;
//		}
//		else {
//			arr[k] = arr[j];
//			j--;
//		}
//		k--;
//	}
//
//	// Sao chép các ph?n t? còn l?i c?a arr1 (n?u có)
//	while (i >= 0) {
//		arr[k] = arr[i];
//		i--;
//		k--;
//	}
//
//	// Sao chép các ph?n t? còn l?i c?a arr2 (n?u có)
//	while (j >= 0) {
//		arr[k] = arr[j];
//		j--;
//		k--;
//	}
//}

istream& operator >> (istream& in, MyArray& b)
{
	cin >> b.n;
	b.value = new int[b.n];
	for (int i = 0; i < b.n; i++)
	{
		in >> b.value[i];
	}
	return in;
}
ostream& operator << (ostream& out, MyArray& b)
{
	for (int i = 0; i < b.n; i++)
	{
		out  << b.value[i] << " ";
	}
	return out;
}

 MyArray operator+ (MyArray& b , MyArray& c)
{
	MyArray d;
	d.n = b.n+c.n;
	d.value = new int[b.n + c.n];
	for ( int i = 0; i < b.n; i++)
		d.value[i] = b.value[i];
	for (int i = 0; i < c.n; i++)
		d.value[i + b.n] = c.value[i];
	return d;
}
int main()
{
	MyArray c, a,b(2,4,6);
	cin >> a;
	c = a + b;
	cout <<c;
	return 0;
}