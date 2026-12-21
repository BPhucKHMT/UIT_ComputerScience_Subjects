#include <iostream>
#include <vector>
using namespace std;


int  main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL);

	int n, x;
	cin >> n >> x;
	vector<int> h(n + 1), s(n + 1);
	for (int i = 1; i <= n; i++) {
		cin  >> h[i];
	}
	for (int i = 1; i <= n; i++) {
		cin >> s[i];
	}


	vector<vector<int>> dp(n + 1, vector<int>(x + 1, 0));

	for (int i = 1; i <= n; i++) {
		for (int j = 0; j <= x; j++) {
			dp[i][j] = dp[i - 1][j]; // khong chon món i
			if (j >= h[i]) { // neu co the chon món i
				dp[i][j] = max(dp[i][j], dp[i - 1][j - h[i]] + s[i]); // chon món i
			}
		}
	}

	cout << dp[n][x];



	return 0;
}
