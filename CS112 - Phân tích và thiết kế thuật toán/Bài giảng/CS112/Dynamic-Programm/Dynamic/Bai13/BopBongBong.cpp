#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n + 2);  // them padding
    a[0] = 1;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    a[n + 1] = 1;

    vector<vector<int>> dp(n + 2, vector<int>(n + 2, 0));

    for (int i = 2; i <= n + 1; ++i) { // do dai doan
        for (int l = 0; l + i <= n + 1; ++l) {
            int r = l + i;
            for (int k = l + 1; k < r; ++k) {
                dp[l][r] = max(dp[l][r],dp[l][k] + dp[k][r] + a[l]*a[k]*a[r]);
            }
        }
    }

    cout << dp[0][n + 1] << endl;
    return 0;
}
