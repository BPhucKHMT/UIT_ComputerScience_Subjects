#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <climits>
#include <stack>
using namespace std;

#define INF INT_MAX
#define MAXN 10000

vector<vector<int>> matrix;
vector<pair<int, int>> adj[MAXN + 1];
map<char, int> charToIndex;
map<int, char> indexToChar;
int n; // số đỉnh (global)

void input_adjacency_list(int v) {
    matrix.resize(v, vector<int>(v, 0));

    for (int i = 0; i < v; i++) {
        char x;
        cin >> x;
        charToIndex[x] = i;
        indexToChar[i] = x;
    }

    for (int i = 0; i < v; i++) {
        for (int j = 0; j < v; j++) {
            int w;
            cin >> w;
            if (w != 0) {
                adj[i].push_back({ j, w });
                matrix[i][j] = w;
            }
        }
    }
}

void dijkstra(char startChar, char endChar) {
    int s = charToIndex[startChar];
    int t = charToIndex[endChar];

    vector<int> dist(n, INF);
    vector<int> parent(n, -1);
    vector<bool> visited(n, false);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> q;

    dist[s] = 0;
    q.push({ 0, s });

    int developedNodes = 0;

    while (!q.empty()) {
        pair<int, int> top = q.top();
        q.pop();
        int kc = top.first;
        int u = top.second;

        if (visited[u]) continue;
        visited[u] = true;
        developedNodes++;

        for (auto& edge : adj[u]) {
            int v = edge.first;
            int w = edge.second;

            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                q.push({ dist[v], v });
            }
        }
    }

    if (dist[t] == INF) {
        cout << "-unreachable-" << endl;
        cout << developedNodes << " 0" << endl;
    }
    else {
        stack<int> path;
        for (int v = t; v != -1; v = parent[v]) {
            path.push(v);
        }

        while (!path.empty()) {
            cout << indexToChar[path.top()];
            path.pop();
            if (!path.empty()) cout << " ";
        }
        cout << endl;
        cout << developedNodes << " " << dist[t] << endl;
    }
}

int main() {
    int v, q;
    cin >> v >> q;
    n = v;
    input_adjacency_list(v);

    while (q--) {
        char start, end;
        cin >> start >> end;
        dijkstra(start, end);
    }

    return 0;
}