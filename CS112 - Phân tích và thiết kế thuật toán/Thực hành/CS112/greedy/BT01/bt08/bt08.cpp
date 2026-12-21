#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int v, e, n;
map<string, int> Dinh;
map<int, vector<int>> graph;
map<int, vector<int>> color;
vector<int> vec; // luu cac dinh xem xet to mau 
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
        int x;
        cin >> x;
        colorIndex[i] = x;
        if (x != -1) {
            color[x].push_back(i);
        }
    }
    for (int i = 0; i < n; i++) {
        string x;
        cin >> x;
        vec.push_back(Dinh[x]);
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
    for (int i = 0; i < n; i++) {
        int node = vec[i];
        int currentColor = colorIndex[node];

        if (currentColor != -1 && IsValidColor(node, currentColor)) { //neu to dung mau roi
            cout << "TRUE" << endl;
            continue;
        }
	    
            bool check = false;
            for (auto it : color) {
                int Color = it.first;
                if (IsValidColor(node, Color)) {
                    cout << Color << endl; 
                    check = true;
                    break;
                }
               }
            if (check == true)
                continue;


            for (int c = 0; ; c++) {
                if (IsValidColor(node, c)) {
                    cout << c << endl;
                    break;
                }
            }
        
    }
}

int main() {
    cin >> v >> e >> n;
    colorIndex.resize(v, -1);  // đảm bảo đủ chỗ
    Input();
    Find();
    return 0;
}
