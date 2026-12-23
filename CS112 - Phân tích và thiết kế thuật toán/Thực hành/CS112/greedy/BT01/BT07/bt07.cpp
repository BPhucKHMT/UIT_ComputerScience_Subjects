#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
using namespace std;

int n, m;
int Time[51];
map <int, vector<int>> machine;
vector<int> time_per_machine(51, 0);

int max_time_result = 1000000;
vector<int> result(51, 0);

void BackTrack(int i) {
    for (int j = 0; j < m; j++) {
        machine[j].push_back(i);
        time_per_machine[j] += Time[i];
        if (i == n - 1) {
            int max_time = 0;
            for (int k = 0; k < m; k++) {
                max_time = max(max_time, time_per_machine[k]);
            }
            if (max_time <= max_time_result) {
                max_time_result = max_time;
                for (int k = 0; k < m; ++k) {
                    for (int job : machine[k]) {
                        result[job] = k; // công việc job gán cho máy k
                    }
                }
            }
        }
        else {
            BackTrack(i + 1);
        }
        machine[j].pop_back();
        time_per_machine[j] -= Time[i];
    }
}

int main() {
    cin >> n >> m;
    for (int i = 0; i < n; i++)
        cin >> Time[i];
    BackTrack(0);
    for (int i = 0; i < n; i++) {
        cout << result[i] << " ";
    }

    return 0;
}
