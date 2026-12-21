#include <iostream>
#include <map>
#include <string>
#include <map>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

const int INF = 10000000;

int v, e;
string s, u;
map <string, int> Dinh;
vector <int> heuristic;


void Input(vector <vector<int>>& matrix) {
	for (int i = 0; i < v; i++) {
		string x;
		cin >> x;
		Dinh[x] = i;
	}
	
	for (int i = 0; i < v; i++) {
		int x; 
		cin >> x;
		heuristic.push_back(x);
	}
	for (int i = 0; i < e; i++) {
		string start, end;
		cin >> start >> end;
		int startIndex = Dinh[start];
		int endIndex = Dinh[end];
		int cost;
		cin >> cost;
		matrix[startIndex][endIndex] = cost;
	}

}


void findPath(vector<vector<int>>& matrix, string s, string u) {
	priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> open;
	vector<bool> closed(v, false);
	vector<bool> inOpen(v, false); // test thu  q co thuoc open khong
	vector<int> g(v, INF);
	vector<int> f(v, INF);
	vector<int> parent(v, -1);
	int cnt = 0;

	int start = Dinh[s];
	int end = Dinh[u];
	g[start] = 0;
	f[start] = heuristic[start];

	open.push({ f[start], start });
	inOpen[start] = true;

	while (!open.empty()) {
		int f_value = open.top().first;
		int p = open.top().second;
		open.pop();
		if (closed[p]) continue; //p da duyet thi bo qua
		closed[p] = true; // chuyen p qua close
		cnt++;

		if (p == end) break; // p la trang thai ket thuc thi thoat

		for (int q = 0; q < v; ++q) {
			int cost = matrix[p][q];
			if (cost > 0) {
				int temp_g = g[p] + cost;
				int temp_f = temp_g + heuristic[q];
				//th1
				if (!inOpen[q] && !closed[q]) {
					g[q] = temp_g;
					f[q] = temp_f;
					parent[q] = p;
					open.push({ f[q], q });
					inOpen[q] = true;
				}
				//th2
				else if (inOpen[q] && !closed[q] && temp_g < g[q]) {
					g[q] = temp_g;
					f[q] = temp_f;
					parent[q] = p;
					open.push({ f[q], q });
				}

				//th3
				else if (closed[q] && temp_g < g[q]) {
					g[q] = temp_g;
					f[q] = temp_f;
					parent[q] = p;
					closed[q] = false;       // Bỏ ra khỏi Close
					cnt--;
					open.push({ f[q], q });  // Thêm lại vào Open
					inOpen[q] = true;        // Cần đánh dấu lại
				}
			}
		}
	}
		//in duong di
		if (closed[end]) {
			vector<int> path;
			for (int cur = end; cur != -1; cur = parent[cur]) {
				path.push_back(cur);
			}
			reverse(path.begin(), path.end());

			map<int, string> indexToName;
			for (const auto& it : Dinh) {
				indexToName[it.second] = it.first;
			}

			for (int i = 0; i < path.size(); ++i) {
				cout << indexToName[path[i]] << " ";
			}
			cout << endl;
			// in so dinh  + do dai
			cout << cnt << " " << g[end] << endl;
		}
		else {
			cout << "-unreachable-" << endl;
			cout << cnt << " " << 0 << endl;
		}
	}

int main() {

	cin >> v >> e;
	cin >> s >> u;
	vector <vector<int>> matrix(v, vector<int>(v, 0));
	Input(matrix);
	findPath(matrix, s, u);
  
	return 0;
}
