#include <iostream>
#include <vector>
using namespace std;
const int MOD = 1000000007;


int main() {
	int n;
	cin >> n;
	vector<vector<int>> dp(n+1, vector<int>(n+1, 0));
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
		{
			char x;
			cin >> x;
			if (x == '*') {
				dp[i][j] = -1;
			}
		}
	}

	if(dp[0][0] != -1) dp[0][0] = 1; // diem khoi dau
	if (dp[n - 1][n - 1] == -1) {
		cout << 0; 
		return 0;
	}
	//tim loi giai
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++) {
			int above = i - 1;
			int left = j - 1;;
			if (dp[i][j] == -1) // nếu duong bi chan thi bo qua
				continue;
			if (above >= 0 && above < n && dp[above][j] != -1) { //co duong phia tren thi +1 cach 
				dp[i][j] = (dp[i][j] + dp[above][j])%MOD; 
			}
			if (left >= 0 && left < n && dp[i][left] != -1) { //co duong ben trai thi +1 cach
				dp[i][j] = (dp[i][j] + dp[i][left])%MOD;
			}
		}
	}


	cout << dp[n - 1][n - 1];


	return 0;
}