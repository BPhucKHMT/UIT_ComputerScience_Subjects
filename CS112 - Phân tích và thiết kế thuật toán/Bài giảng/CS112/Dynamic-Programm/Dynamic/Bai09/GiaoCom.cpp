    #include <iostream>
    #include <algorithm>
    #include<vector>
    #include <queue>
    #include <cstring>
    using namespace std;

    const int MAXN = 200005;
    const int LOGN = 20; 

    vector<int> graph[MAXN];
    int depth[MAXN];
    int parent[MAXN][LOGN]; 

    void buildLCA(int n, int root = 1) {
        fill(depth, depth + n + 1, 0);
        memset(parent, 0, sizeof(parent));
        vector<bool> visited(n + 1, false);

        queue<int> q;
        q.push(root);
        visited[root] = true;
        depth[root] = 0;
        parent[root][0] = 0; 

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : graph[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    depth[v] = depth[u] + 1;
                    parent[v][0] = u;
                    q.push(v);
                }
            }
        }

        for (int j = 1; j < LOGN; j++) {
            for (int i = 1; i <= n; i++) {
                if (parent[i][j - 1] != 0) {
                    parent[i][j] = parent[parent[i][j - 1]][j - 1];
                }
                else {
                    parent[i][j] = 0;
                }
            }
        }
    }

    int LCA(int u, int v) {
        if (depth[u] < depth[v]) swap(u, v);
        int diff = depth[u] - depth[v];
        for (int j = 0; j < LOGN; j++) {
            if (diff & (1 << j)) {
                u = parent[u][j];
            }
        }

        if (u == v) return u;

        for (int j = LOGN - 1; j >= 0; j--) {
            if (parent[u][j] != parent[v][j]) {
                u = parent[u][j];
                v = parent[v][j];
            }
        }

        return parent[u][0];
    }

    int main() {
        ios_base::sync_with_stdio(false);
        cin.tie(NULL);

        int n, q;
        cin >> n >> q;
        for (int i = 0; i < n - 1; i++) {
            int a, b;
            cin >> a >> b;
            graph[a].push_back(b);
            graph[b].push_back(a);
        }

        buildLCA(n);

        while (q--) {
            int a, b;
            cin >> a >> b;
            int lca = LCA(a, b);
            int distance = depth[a] + depth[b] - 2 * depth[lca];
            cout << distance << "\n";
        }

        return 0;
    }