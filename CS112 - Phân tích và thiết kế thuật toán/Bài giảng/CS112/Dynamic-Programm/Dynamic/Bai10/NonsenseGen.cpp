#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;


int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    int total = 0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        total += a[i];
    }
    vector<bool> dp(total + 1, false);
    dp[0] = true;

    for (int i = 0; i < n; ++i) {
        for (int j = total; j >= a[i]; --j) {
            if (dp[j - a[i]]) {
                dp[j] = true;
            }
        }
    }

    vector<int> res;
    for (int i = 1; i <= total; ++i) {
        if (dp[i]) res.push_back(i);
    }

    cout << res.size() << "\n";
    for (int x : res) cout << x << " ";

    return 0;
}
