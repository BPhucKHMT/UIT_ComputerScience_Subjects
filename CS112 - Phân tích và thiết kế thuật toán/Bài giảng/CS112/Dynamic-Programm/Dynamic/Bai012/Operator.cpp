#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*';
}

int compute(int a, int b, char op) {
    if (op == '+') return a + b;
    if (op == '-') return a - b;
    return a * b;
}

vector<int> Calculate(const string& input) {
    vector<int> results;
    for (int i = 0 ; i < input.size() ; ++i) {
        char c = input[i];
        if (isOperator(c)) {
            vector<int> left = Calculate(input.substr(0, i));
            vector<int> right = Calculate(input.substr(i + 1));
            for (int l : left) {
                for (int r : right) {
                    results.push_back(compute(l, r, c));
                }
            }
        }
    }

        if (results.empty()) {
        results.push_back(stoi(input));
    }
    return results;
}

int main() {
    string expr;
    cin >> expr;

    vector<int> results = Calculate(expr);
    sort(results.begin(), results.end());
    for (int v : results) {
        cout << v << endl;
    }
    return 0;
}
