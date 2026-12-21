#include <iostream>
#include <vector>
#include <set>
#include <string>
using namespace std;



int main() {
	string num;
	cin >> num;
	int Delete;
	cin >> Delete;
	int n = num.length();
	for (int i = 1; i <= Delete; i++) {
		int min = stoi(num.substr(0, n - i + 1));
		int min_index = -1;
		for (int j = 0; j < n - i +1 ; j++) {
			string temp = num;
			temp.erase(j, 1);
			int temp_num = stoi(temp);
			if (temp_num < min) {
				min = temp_num;
				min_index = j;
			}
		}
		if (min_index != -1) {
			num.erase(min_index, 1);
		}
	}
	cout << stoi(num) << endl;

	return 0;
}