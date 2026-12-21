#include <iostream>
using namespace std;
#include <vector>
#include <algorithm>


int n;

int main() {
	ios::sync_with_stdio(false);
	cin.tie(NULL);
	int Max = 1;
	cin >> n;
	vector <long long> a(n+1 , 0 );
	for (int i = 0; i < n; i++) {
		cin >> a[i];
	}
	vector<long long> L;
	for (int i = 0; i < n; i++) {
		auto it = lower_bound(L.begin(), L.end(), a[i]);
		if (it == L.end()) {
			L.push_back(a[i]);
		}
		else {
			*it = a[i]; // neu tim duoc so lon hon dau tien thi thay so do bang a[i]
		}
	}

	cout << L.size() << "\n";
	for (auto it : L) {
		cout << it << " ";
	}


	return 0;
}