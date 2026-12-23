#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

string getStringWithoutVisited( string s, const vector<bool>& visited, int skip = -1) {
    string result = "";
    for (int i = 0; i < s.length(); ++i) {
        if (!visited[i] && i != skip) {
            result += s[i];
        }
    }
    return result;
}

void DeleteKDigits(string& s, int n) {
    if (n > s.length()) {
		cout << "error" << endl;
		return;
	}

    if (n == s.length()) {
        cout << 0 << endl;
        return;
    }
    
	vector<bool> visited(s.length(), false);
    for (int cnt = 0; cnt < n; ++cnt) {
		int bestIndex = -1;
		string minString = s;

        for (int i = 0; i < s.length(); ++i) {
            if (!visited[i]) {
				string temp = getStringWithoutVisited(s, visited, i); // lay ra chuoi da xoa vi tri thu i
                if (bestIndex == -1 || stoi(temp) < stoi(minString)) {
					minString = temp;
					bestIndex = i;
				}
			}
		}

		visited[bestIndex] = true;
	}

	string result = "";
    for (int i = 0; i < s.length(); ++i) {
        if (!visited[i]) {
			result += s[i];
		}
	}

    cout << stoi(result);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int n;
    cin >> s >> n;
    DeleteKDigits(s, n);
    return 0;
}
