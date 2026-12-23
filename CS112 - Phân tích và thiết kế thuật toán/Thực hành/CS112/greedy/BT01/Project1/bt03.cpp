#include <iostream>
#include <vector>
#include <queue>
using namespace std;


int m, n;
int a[5001][5001];

int dx[8] = { 0, -1, 1, 0, -1, -1, 1, 1 };
int dy[8] = { -1, 0, 0, 1, -1, 1, -1, 1 };
int X1, Y1;
int X2, Y2;

int d[5001][5001]; // luu lai so buoc da di o o vuong do


void input() {
	cin >> m >> n;
	cin >> X1 >> Y1;
	cin >> X2 >> Y2;
	X1 = m - 1 - X1;
	X2 = m - 1 - X2;
	for (int i = 0; i < m; i++) {
		for (int j = 0; j < n; j++) {
			cin >> a[i][j];
		}
	}
}

void Search(int i, int j) {
	queue <pair<int ,int>> open;
	open.push({ i, j });
	vector<vector<bool>> closed(m, vector<bool>(n, false));
	closed[i][j] = true;
	d[i][j] = 0;
	while (!open.empty()) {
		pair<int, int> p = open.front();
		open.pop();
		for (int k = 0; k < 8; k++) {
			int ni = p.first + dx[k];
			int nj = p.second + dy[k];
			if (ni >= 0 && ni < m && nj >= 0 && nj < n && !closed[ni][nj] && a[ni][nj] == 0) {
				open.push({ ni, nj });
				closed[ni][nj] = true;
				d[ni][nj] = d[p.first][p.second] + 1;
			}
		}
	}
	if (!closed[X2][Y2]) {
		cout << -1 << endl;
		return;
	}
	else {
		cout << d[X2][Y2] << endl;
		return;	
	}

}

int main() {

	input();
	Search(X1, Y1);
	return 0;
}