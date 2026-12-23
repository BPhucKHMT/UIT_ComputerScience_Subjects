
#include <bits/stdc++.h>
using namespace std;
const int INF = 10000000;

class Graph {
public:
    vector<vector<int>> matrix;
    vector<string> names;
    unordered_map<string, int> toIndex;

    void inputGraph(int v) {
        matrix.assign(v, vector<int>(v, 0));
        names.resize(v);
        string s;
        for (int i = 0; i < v; ++i) {
            cin >> s;
            names[i] = s;
            toIndex[s] = i;
        }
        for (int i = 0; i < v; ++i)
            for (int j = 0; j < v; ++j)
                cin >> matrix[i][j];
    }

    void Dijkstra(int src, int g, int v) {
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> open;

        vector<bool> closed(v, false);
        vector<int> d(v, INF), parent(v, -1);

        d[src] = 0;
        open.push({ 0, -src });

        int cnt = 0; // dem dinh duyet
        bool found = false;

        while (!open.empty()) {
            auto [du, n_u] = open.top();
            open.pop();
            int u = -n_u;

            if (closed[u])
                continue;
            closed[u] = true;
            cnt++;

            if (u == g) {
                found = true;
                break;
            }

            // mo cac dinh ke q sau p
            for (int q = 0; q < v; q++) {
                int w = matrix[u][q];
                if (w > 0 && !closed[q] && d[q] > du + w) {
                    d[q] = du + w;
                    parent[q] = u;
                    open.push({ d[q], -q });
                }
            }
        }

        if (!found) {
            cout << "-unreachable-\n"
                << cnt << " 0\n";
        }
        else {
            vector<int> path;
            for (int cur = g; cur != -1; cur = parent[cur])
                path.push_back(cur);
            reverse(path.begin(), path.end());

            for (size_t i = 0; i < path.size(); ++i) {
                cout << names[path[i]]
                    << (i + 1 < path.size() ? ' ' : '\n');
            }
            cout << cnt << " " << d[g] << "\n";
        }
    }
};

int main() {

    int v, n;
    cin >> v >> n;
    Graph G;
    G.inputGraph(v);


    vector<pair<int, int>> q(n);
    for (int i = 0; i < n; ++i) {
        string X, Y;
        cin >> X >> Y;
        int start = G.toIndex[X];
        int end = G.toIndex[Y];
        q[i] = { start ,  end };
    }

    for (auto it : q)
    {
        G.Dijkstra(it.first, it.second, v);
        cout << endl;
    }
    return 0;
}
