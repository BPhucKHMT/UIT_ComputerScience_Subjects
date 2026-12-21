#include <iostream>
#include <vector>
using namespace std;

const int MOD = 1000000007;

int a[] = { 0, 1, 2, 3, 4, 5, 6 };

int main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL);

	int S;
	cin >> S;

	vector<int> f (1000001);
	f[0] = 1; // không chọn số nào thì có 1 cách tạo ra 0
	for (int s = 1; s <= S; s++) {
		for (int i = 1; i <= 6; i++) {
			if (s - a[i] >= 0) {
				f[s] = (f[s] + f[s - a[i]]) % MOD;
			}
		}
	}

	cout << f[S];
	

	return 0;
}
