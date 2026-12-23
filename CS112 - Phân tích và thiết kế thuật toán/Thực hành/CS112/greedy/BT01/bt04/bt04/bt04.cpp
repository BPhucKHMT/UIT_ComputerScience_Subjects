#include <iostream>
#include <vector>
#include <queue>
#include <set>
using namespace std;

int n, m;


int find_machine(int n, vector<vector<int>> machine) { // tim may hoat
	int min_time = 100000000;
	int index = -1;
	for (int i = 0; i < m; i++) {
		int total = 0;
		for (int j = 0; j < machine[i].size(); j++) {
			total += machine[i][j];
		}
		if (total < min_time)
		{
			min_time = total;
			index = i;
		}
	}
	return index;
}

int main() {

	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin >> n >> m;
	vector<vector<int>> machine(n, vector<int>(m));
	vector <int> time;
	
	multiset <int , greater<int>> time_sort;

	for (int i = 0; i < n; i++) {
		int x;
		cin >> x;
		time.push_back(x); // save index
		time_sort.insert(x); // sort
		
	}

	for (auto it : time_sort) {
		int index = find_machine(n, machine); // tim may chay it thoi gian nhat
		machine[index].push_back(it);
	}


	for (auto it : time) {
		for (int i = 0; i < m; i++) {
			for (int j = 0; j < machine[i].size(); j++) {
				if (machine[i][j] == it) {
					cout << i << " ";
					machine[i].erase(machine[i].begin() +j);
					break;
				}
			}
		}
	}
	return 0;
}