
#include <iostream>
#include <map>
#include <vector>
using namespace std;

int BinarySearch(vector<tuple<float, float, float>> a, int n, tuple<float, float, float> x)
{
    int l = 0;
    int r = n - 1;
    int count = 1;
    while (l <= r)
    {
        int m = (l + r) / 2;
        if (get<0>(x) > get<0>(a[m]))
        {
            l = m + 1;
            count++;
        }
        else if (get<0>(x) < get<0>(a[m]))
        {
            r = m - 1;
            count++;
        }
        else if (get<1>(x) > get<0>(a[m]))
        {
            l = m + 1;
            count++;
        }
        else if (get<1>(x) < get<1>(a[m]))
        {
            r = m - 1;
            count++;
        }
        if (get<2>(x) > get<2>(a[m]))
        {
            l = m + 1;
            count++;
        }
        else if (get<2>(x) < get<2>(a[m]))
        {
            r = m - 1;
            count++;
        }
        else
            return count;
    }
    return 0;
}

int main()
{
    vector <char> a (10,'\0');
    
    char  ds [10];
    for (int i = 0; i < 10; i++)
    {
        cin >> ds[i];
	}
  
    for (int i = 0; i < 10; i++)
    {
        int HKey = abs((int(ds[i]) - int('a')+1) % 10);
        if (a[HKey] != '\0')
            break;
        else
            a[HKey] = ds[i];
    }
    for(int i = 0 ; i < 10 ; i++)
        cout << a[i] << " ";
    return 0;
}