#include <iostream>
#include <vector>
using namespace std;


int  main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL);

	int n, W;
	cin >> n >> W;
	vector<int> w(n + 1), v(n + 1); 
	for (int i = 1; i <= n; i++) {
		cin>>w[i] >> v[i];
	}

	vector<vector<long long>> dp (n + 1, vector<long long>(W + 1, 0));
	
	for (int i = 1; i <= n; i++) {
		for (int j = 0; j <= W; j++) {
			dp[i][j] = dp[i - 1][j]; // khong chon món i
			if (j >= w[i]) { // neu co the chon món i
				dp[i][j] = max(dp[i][j], dp[i - 1][j - w[i]] + v[i]); // chon món i
			}
		}
	}

	cout << dp[n][W];



	return 0;
}
