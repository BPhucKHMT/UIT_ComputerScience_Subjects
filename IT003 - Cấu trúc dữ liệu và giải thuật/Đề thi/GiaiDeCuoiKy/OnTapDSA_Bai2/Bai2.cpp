//#include <iostream>
//#include <vector>
//#include <map>
//#include <string>
//#include <set>
//using namespace std;
//
//void Input(int v, map<string, int>& mp, int e, vector<vector<int> >& G)
//{
//    for (int i = 0; i < v; i++) {
//        string s; cin >> s;
//        mp[s] = i;
//    }
//    for (int i = 0; i < e; i++) {
//        string s1, s2; cin >> s1 >> s2;
//        int trongso; cin >> trongso;
//        G[mp[s1]][mp[s2]] = 1;
//        G[mp[s2]][mp[s1]] = 1;
//    }
//}
//
//void XuatDinhCoBacK(int v, map<string, int> mp, int e, vector<vector<int > > G, int k)
//{
//    bool flag = false;
//    for (int i = 0; i < v; i++) {
//        int s = 0;
//        for (int j = 0; j < v; j++)
//            s += G[i][j];
//        cout << s << endl;
//
//        //if (s == k) {
//        //    flag = true;
//        //    for (auto it : mp)
//        //        if (it.second == i)
//        //            cout << it.first << " ";
//       // }
//    }
//    if (flag)
//        cout << "No find";
//}
//
//int main()
//{
//    int v, e; //v là số đỉnh, e là số cạnh
//    cin >> e >> v;
//    vector<vector<int>> G(v, vector<int>(v, 0)); // ma trận kề
//    map<string, int> v_index; // Danh sách ánh xạ tên đỉnh --> index
//    Input(v, v_index, e, G);
//    int k; cin >> k;
//    XuatDinhCoBacK(v, v_index, e, G, k);
//    return 0;
//}
//
//

#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <set>
using namespace std;

void Input(map<string, int>& index, int canh, int dinh, map<int, map<int, int>>& Matrix, int Bac[])
{
	for (int i = 0; i < dinh; i++)
	{
		string Nuoc;
		cin >> Nuoc;
		index[Nuoc] = i;
		Bac[i] = 0;

	}
	for (int i = 0; i < canh; i++)
	{
		string n1;
		string n2;
		int TrongSo;
		cin >> n1;
		cin >> n2;
		cin >> TrongSo;
		Matrix[index[n1]][index[n2]] = TrongSo;
		Matrix[index[n2]][index[n1]] = TrongSo;
		Bac[index[n1]]++;
		Bac[index[n2]]++;


	}
}



void DegreeK(map<string, int> index, int canh, int dinh, map<int, map<int, int>> Matrix, int degree, int Bac[])
{
	bool flag = 0;
	for (int i = 0; i < dinh; i++)
	{
		/*if (Bac[i] == degree)
		{
			flag = 1;
			for (auto it = index.begin(); it != index.end(); it++)
				if ((*it).second == i)
				{
					cout << (*it).first << " ";
					break;
				}
		}*/
		cout << Bac[i] << endl;
	}
	if (flag != 0)
		cout << "No find ";
}
int main()
{
	map <string, int> index;
	int canh, dinh;
	cin >> canh >> dinh;
	int Bac[1001];
	map <int, map<int, int>> Matrix;
	Input(index, canh, dinh, Matrix, Bac);
	int degree;
	cin >> degree;

	DegreeK(index, canh, dinh, Matrix, degree, Bac);
	return 0;
}