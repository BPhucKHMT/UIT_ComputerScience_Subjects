//#include <iostream>
//#include <vector>
//#include <algorithm>
//using namespace std;
//
//int main() {
//    ios::sync_with_stdio(false);
//    cin.tie(NULL);
//
//    int n;
//    cin >> n;
//    vector<long long> a(n);
//    for (int i = 0; i < n; i++) {
//        cin >> a[i];
//    }
//
//    vector<int> L;      
//    vector<int> pos;             
//    vector<int> trace(n, -1);    
//
//    for (int i = 0; i < n; ++i) {
//        auto it = lower_bound(L.begin(), L.end(), a[i]);
//        int idx = it - L.begin();
//
//        if (it == L.end()) {
//            L.push_back(a[i]);
//            pos.push_back(i);
//        }
//        else {
//            *it = a[i];
//            pos[idx] = i;
//        }
//
//        if (idx > 0)
//            trace[i] = pos[idx - 1];
//    }
//
//    vector<long long> lisPath;
//    int cur = pos.back();
//    while (cur != -1) {
//        lisPath.push_back(a[cur]);
//        cur = trace[cur];
//    }
//
//    reverse(lisPath.begin(), lisPath.end());
//
//    cout  << lisPath.size() << '\n';
//    for (auto it : lisPath)
//        cout << it << ' ';
//
//    return 0;
//}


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
	vector <long long> a(n + 1, 0);
	vector<int> trace(n, -1);
	int lastIndex = 0;
	for (int i = 0; i < n; i++) {
		cin >> a[i];
	}
	vector<long long> LLS(n + 1, 1);
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < i; j++) {
			if (a[i] > a[j] && LLS[i] < LLS[j] + 1) {
				LLS[i] = LLS[j] + 1;
				trace[i] = j;
			}
		}
		if (LLS[i] > Max) {
			Max = LLS[i];
			lastIndex = i;
		}
	}


	vector<long long> lisPath;
	int current = lastIndex;
	while (current != -1) {
		lisPath.push_back(a[current]);
		current = trace[current];
	}


	reverse(lisPath.begin(), lisPath.end());

	cout  << Max << '\n';
	for (long long val : lisPath)
		cout << val << ' ';


	return 0;
}


