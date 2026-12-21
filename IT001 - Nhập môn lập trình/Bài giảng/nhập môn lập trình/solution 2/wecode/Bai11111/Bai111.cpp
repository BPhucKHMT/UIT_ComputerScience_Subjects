#include <iostream>
#include <map>
using namespace std;
const int Mod = 1e9 + 7;

long long x, y;
void extended_euclid(long long a, long long b) {
	if (b == 0) {
		x = 1;
		y = 0;
	}
	else {
		extended_euclid(b, a % b);
		long long temp = x;
		x = y;
		y = temp - (a / b) * y;
	}
}

long long giaithua(int n) {
	long long ans = 1;
	for (int i = 2; i <= n; i++) {
		ans *= i;
		ans %= Mod;
	}
	return ans;
}

int main() {
	string s; cin >> s;
	map<char, int> mp;
	int n = s.size();
	for (int i = 0; i < n; i++) {
		mp[s[i]]++;
	}
	long long ans = giaithua(n);
	for (auto tmp : mp) {
		if (tmp.second != 1) {
			long long res = giaithua(tmp.second);
			extended_euclid(res, Mod);
			x = (x % Mod + Mod) % Mod;
			ans *= x % Mod;
			ans %= Mod;
		}
	}
	cout << ans;
}