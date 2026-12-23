#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
using namespace std;

int minEditDistance(const string& s1, const string& s2) {
    int n = s1.size();
    int m = s2.size();
    vector<vector<int>> dp(n + 1, vector<int>(m + 1));

    for (int i = 0; i <= n; ++i) dp[i][0] = i; //so buoc de xoa toan bo ky tu cua s1
    for (int j = 0; j <= m; ++j) dp[0][j] = j; //so buoc de them toan bo ky tu cua s2

    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            if (s1[i - 1] == s2[j - 1])
                dp[i][j] = dp[i - 1][j - 1];
            else
                dp[i][j] = min({
                    dp[i - 1][j] + 1,     // delete
                    dp[i][j - 1] + 1,     // insert
                    dp[i - 1][j - 1] + 1  // replace
                    });

    return dp[n][m];
}

int main() {
    string s1, s2;
    cin >> s1 >> s2;
    int result = minEditDistance(s1, s2);
    cout << result;
    return 0;
}
