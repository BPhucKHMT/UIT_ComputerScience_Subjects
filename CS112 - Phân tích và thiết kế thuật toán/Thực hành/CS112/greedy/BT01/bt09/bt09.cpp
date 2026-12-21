#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <algorithm>
#include <set>
using namespace std;

int v, e;
map<string, int> Dinh;
map<int, vector<int>> graph;
vector<int> colorIndex;



void Input() {
    for (int i = 0; i < v; i++) {
        string x;
        cin >> x;
        Dinh[x] = i;
    }
    for (int i = 0; i < e; i++) {
        string x, y;
        cin >> x >> y;
        int u = Dinh[x];
        int v = Dinh[y];
        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    for (int i = 0; i < v; i++) {
        colorIndex[i] = -1; 
    }
 
}



bool IsValidColor(int node, int currentColor) {  //tim cac dinh lan can xem co su dung mau nay chua
    for (int neighbor : graph[node]) {
        if (colorIndex[neighbor] == currentColor)
            return false;
    }
    return true;
}



void Find() {
    for (int i = 0; i < v; i++) {
        int node = i;
        int currentColor = colorIndex[node];

        for (int c = 0; c<= 16777215; c++) {
            if (IsValidColor(node, c)) {
                colorIndex[node] = c;
                break;
            }
        }

    }

    for (int i = 0; i < v; i++) {
		cout << colorIndex[i] << " ";
	}
}

int main() {

    cin >> v >> e;
    colorIndex.resize(v, -1);  
    Input();
    Find();
    return 0;
}
