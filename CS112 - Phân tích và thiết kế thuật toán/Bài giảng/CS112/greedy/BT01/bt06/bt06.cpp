#include <iostream>
#include <vector>
#include <queue>
#include <set>

using namespace std;

int n, m;
vector<int> results;

void input(vector<vector<int>>& time_machine) {
	for (int i = 0; i < m; i++) {
		for (int j = 0; j < n; j++)
		{
			int x;
			cin >> x;
			time_machine[i][j] = x;
		}
	}

}

void Find(vector<int>& time_per_machine, vector<vector<int>>& time_machine) {
	for (int j = 0; j < n; j++) {
		int min_total = 1000000;
		int index = -1;

		for (int i = 0; i < m; i++) {

			if(time_machine[i][j] == -1) continue; // bo qua neu may khong thuc hien duoc cong vien do
				int total = time_per_machine[i] + time_machine[i][j];
				if (total < min_total) {
					min_total = total;
					index = i;
				}
		}

		time_per_machine[index] += time_machine[index][j];
		results.push_back(index);
	}

	for (auto it : results) {
		cout << it << " ";
	}
}



int main() {

	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> n >> m;
	vector<vector<int>> time_machine(m, vector<int>(n));
	vector<int> time_per_machine(m, 0);
	input(time_machine);
	Find(time_per_machine, time_machine);


	return 0;
}