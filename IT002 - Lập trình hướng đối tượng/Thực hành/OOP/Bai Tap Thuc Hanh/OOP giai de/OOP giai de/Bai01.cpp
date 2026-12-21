#include <iostream>
using namespace std;


class IntArr {
private:
	int count;
	int* value;
public:
	IntArr();
	IntArr(int, int = 0);
	IntArr(const IntArr&);
	IntArr concat(const IntArr&);
	void push(int);
	friend istream& operator >> (istream& is, IntArr&);
	friend ostream& operator << (ostream& os, const IntArr&);
};

IntArr::IntArr()
{
	count = 0;
}

IntArr::IntArr(int n, int so)
{
	count = n;
	value = new int[count];
	for (int i = 0; i < count; i++)
	{
		value[i] = so;
	}
}

IntArr::IntArr(const IntArr& l1)
{
	count = l1.count;
	value = new int[count];
	for (int i = 0; i < count; i++)
	{
		value[i] = l1.value[i];
	}
}

IntArr IntArr::concat(const IntArr& l1)
{
	IntArr temp(count + l1.count);
	int vt = 0;
	for (int i = 0; i < count; i++)
	{
		temp.value[vt++] = value[i];
	}

	for (int i = 0; i < l1.count; i++)
	{
		temp.value[vt++] = l1.value[i];
	}
	return temp;
}

void IntArr::push(int v)
{
	IntArr temp(1, v);
	*this = this->concat(temp);
}

istream& operator >> (istream& is, IntArr& l1)
{
	cout << "Nhap n ";
	is >> l1.count;
	l1.value = new int[l1.count];
	for (int i = 0; i < l1.count; i++)
		is >> l1.value[i];
	return is;
}

ostream& operator<< (ostream& os, const IntArr& l1)
{
	os<< "So phan tu " << l1.count<< endl;
	for (int i = 0; i < l1.count; i++)
	{
		os << l1.value[i] << " ";
	}

	return os;
	
}
int main(){
	IntArr l1;
	IntArr l2(3, 2);

	IntArr l3(2);
	IntArr l4 = l2.concat(l3);
	l2.push(3);
	cout << l4 << endl;
	cout << l2;
	return 0;

}