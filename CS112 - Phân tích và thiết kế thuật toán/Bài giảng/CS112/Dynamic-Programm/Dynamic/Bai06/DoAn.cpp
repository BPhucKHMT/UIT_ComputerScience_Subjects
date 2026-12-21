#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class Projects {
public:
    int start, end;
    long long credit;

};

bool cmp(const Projects& a, const Projects& b) {
	return a.end < b.end;
}

int  main() {
    ios::sync_with_stdio(false);    
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<Projects> projects(n);

    for (int i = 0; i < n; ++i) {
        cin >> projects[i].start >> projects[i].end >> projects[i].credit;

    }
    
    sort(projects.begin(), projects.end(), cmp);
    vector<int> ends(n);
    for (int i = 0; i < n; i++) {
        ends[i] = projects[i].end;
    }
    
    
    vector<long long> dp(n);
   
    for (int i = 0; i < n; ++i) {
        int low = 0, high = i - 1, j = -1;
        // tìm đồ án j sao cho end[j] < start[i]
        while (low <= high) {
            int mid = (low + high) / 2;
            if (projects[mid].end < projects[i].start) {
                j = mid;
                low = mid + 1;
            }
            else {
                high = mid - 1;
            }
        }

        dp[i] = max(i > 0 ? dp[i - 1] : 0, (j != -1 ? dp[j] : 0) + projects[i].credit);
    }

    cout << dp[n - 1];
    return 0;
}
