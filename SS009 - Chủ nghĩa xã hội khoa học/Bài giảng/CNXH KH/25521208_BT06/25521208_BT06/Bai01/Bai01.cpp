#include <iostream>
using namespace std;
#include <algorithm>
#include <string>
#include <cmath>
#include <set>
#include <map>
#include <vector>


map<string, int> Dinh;


int findRoad(const vector<string>& path, const map<string, map<string, int>>& adj) {
    int totalWeight = 0;

    for (size_t i = 0; i < path.size() - 1; ++i) {
        auto it = adj.find(path[i]);
        if (it == adj.end()) return 0;

        auto next = it->second.find(path[i + 1]);
        if (next == it->second.end()) return 0;

        totalWeight += next->second;
    }

    return totalWeight;
}

void Nhap( int e ,int n,  map<string, map<string, int>>& mp)
{
    

    for (int i = 0; i < e; i++)
    {
		string x, y;
        int z;
		cin >> x >> y >> z;
        mp[x][y] = z;

	}

    while (n) {
        
        vector<string> v;
        while (1)
        {
            string c;
            cin >> c;
            if (c == ".")
                break;
            v.push_back(c);
        }
        int totalWeight = findRoad(v, mp);
        n--;
        if (totalWeight == 0) {
            cout << "FALSE" << endl;
        }
        else {
            cout << totalWeight << endl;
        }
    }

}







int main() {
    //v đỉnh , e cạnh
    int e;
    int n;
    cin >> e>> n;
    map<string, map<string,int>> mp;

    Nhap(e,n, mp);

 


    return 0;
}