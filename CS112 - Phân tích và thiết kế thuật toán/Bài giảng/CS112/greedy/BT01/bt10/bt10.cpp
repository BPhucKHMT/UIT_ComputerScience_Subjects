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
int min_color ;
vector<int> result;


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


void Check() {
    set<int> usedColors(colorIndex.begin(), colorIndex.end());
    int max = usedColors.size(); // tim truong hop co mau toi thieu
    if (max < min_color) {
        min_color = max;
        result = colorIndex;
    }
}
void Print() {
    for (int i = 0; i < v; i++) {
        cout << result[i] << " ";
    }
}

void Find(int i) {
    for (int j = 0; j < min_color; j++) {
        if (IsValidColor(i, j)) {
            colorIndex[i] = j;
            if (i == v - 1)
                Check();
            else
                Find(i + 1);
            colorIndex[i] = -1;
        }
    }
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> v >> e;
    colorIndex.resize(v, -1);
    min_color = v;
    Input();
    Find(0);
    Print();
    return 0;
}