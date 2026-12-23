#include <iostream>
using namespace std;
#include <vector>

int n;
int q;

int main() {
	ios::sync_with_stdio(false);	
	cin.tie(NULL);

	cin >> n >> q;
	vector<long long> prefixSum(n + 1, 0);
	for (int i = 1; i <= n; i++) {
		long long x;
		cin >> x;
		prefixSum[i] = prefixSum[i - 1] + x;
	}

	for (int i = 0; i < q; i++) {
		int l, r;
		cin >> l >> r;
		cout << prefixSum[r] - prefixSum[l - 1] << '\n';
	}

	return 0;
}