#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct Building {
    int l, r, h;
};

struct Point {
    int x, y;
};

vector<Point> Merge( vector<Point> a,  vector<Point> b) {
    vector<Point> res;
    int i = 0, j = 0;
    int h1 = 0, h2 = 0;

    while (i < a.size() && j < b.size()) {
        int curX;
        if (a[i].x < b[j].x) {
            curX = a[i].x;
            h1 = a[i].y;
            i++;
        }
        else if (a[i].x > b[j].x) {
            curX = b[j].x;
            h2 = b[j].y;
            j++;
        }
        else {
            curX = a[i].x;
            h1 = a[i].y;
            h2 = b[j].y;
            i++;
            j++;
        }

        int maxH = max(h1, h2);
        if (res.empty() || res.back().y != maxH)
            res.push_back({ curX, maxH });
    }

    while (i < a.size()) res.push_back(a[i++]);
    while (j < b.size()) res.push_back(b[j++]);

    return res;
}
//chia de tri
vector<Point> Solve( vector<Building> b , int l, int r) {
    if (l == r) {
        vector<Point> res;
        res.push_back({ b[l].l, b[l].h });
        res.push_back({ b[l].r, 0 });
        return res;
    }

    int mid = (l + r) / 2;
    vector<Point> leftSky = Solve(b, l, mid);
    vector<Point> rightSky = Solve(b, mid + 1, r);
    return Merge(leftSky, rightSky);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<Building> b(n);
    for (int i = 0; i < n; ++i) {
        cin >> b[i].l >> b[i].r >> b[i].h;
    }

    vector<Point> result = Solve(b, 0, n - 1);
    //xuat ket qua
    for (auto it : result) {
        cout << it.x << " " << it.y << endl;
    }

    return 0;
}
