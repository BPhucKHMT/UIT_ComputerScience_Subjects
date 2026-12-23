#include <iostream>
#include <string>
using namespace std;

#define M 100
#define numbucket 100

struct USER
{
	string username;
	string password;

};

struct NODE
{
	USER key;
};
// Khai báo kiểu con trỏ chỉ node
typedef struct NODE* HASHTABLE[M];

int HF(string user) {
	int s = 0;
	for (int i = 0; i < user.length(); i++)
		s += int(user[i]) * i;
	return s % numbucket;
}

void CreateHashTable(HASHTABLE& H, int n)
{
	for (int i = 0; i < m; i++)
	{
		string user;
		string pass;
		for
	}
}
