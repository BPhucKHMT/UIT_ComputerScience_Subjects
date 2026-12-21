#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <unordered_map>
using namespace std;

int e;
string s;
int v;
map<string, int> Dinh;
map<int, string> Index; // từ số sang đỉnh
map<string, map<string, int>> graph;
vector<bool> visited(1000, false);

int min_distance = 1e9;
vector<string> result_path;
vector<string> current_path;
int current_distance = 0;

void input() {
    for (int i = 0; i < e; i++) {
        string x, y;
        int w;
        cin >> x >> y >> w;
        graph[x][y] = w;
    }
    int cnt = 0;
    for (auto& it : graph) {
        Dinh[it.first] = cnt;
        Index[cnt] = it.first;
        cnt++;
    }
    v = graph.size(); // số đỉnh
}

void Print() {
    if (!result_path.empty()) {
        for (const auto& name : result_path) {
            cout << name << " ";
        }
        cout << endl;
    }
}

void Check() {
    string last = current_path.back();
    if (graph[last].count(s)) {
        int total = current_distance + graph[last][s];
        if (total < min_distance) {
            min_distance = total;
            result_path = current_path;
            result_path.push_back(s); 
        }
    }
}

void Find(int i, string current) {
   

    for (auto& it : graph[current]) {
        string neighbor = it.first;
        int weight = it.second;
        if (!visited[Dinh[neighbor]]) {
            visited[Dinh[neighbor]] = true;
            current_path.push_back(neighbor);
            current_distance += weight;

            if (i == v-2 ) { // bo 2 dinh dau va cuoi
                Check();
                
            }
            else {
                Find(i + 1, neighbor);
            }
            visited[Dinh[neighbor]] = false; // quay lui
            current_path.pop_back();
            current_distance -= weight;
        }
    }
}

int main() {
    cin >> e >> s;
    input();
    visited[Dinh[s]] = true;
    current_path.push_back(s); //xet dinh dau vao luon
    Find(0, s);
    Print();
   

    return 0;
}
