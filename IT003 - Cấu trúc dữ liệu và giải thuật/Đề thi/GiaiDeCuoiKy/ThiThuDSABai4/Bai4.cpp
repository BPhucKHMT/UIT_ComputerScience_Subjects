#include <iostream>
using namespace std;
#define Empty -100

struct Node
{
	int value;
	Node* pNext;
};

struct List {
	Node* pHead;
	Node* pTail;

};

Node* CreateNode(int x)
{
	Node* p = new Node;
	p->value = x;
	p->pNext = NULL;
	return p;
}

void AddTail(List& L, Node* p)
{
	if (L.pHead == NULL && L.pTail == NULL)
		L.pHead = L.pTail = p;
	else
	{
		L.pTail->pNext = p;
		L.pTail = p;
	}
}
struct HashTable {
	int M;
	float Load;
	int current_size;
	List* table;
};

int Hash( HashTable ht ,int key)
{
	return key % ht.M;
}

int Hash_Linear(HashTable ht, int key, int i)
{
	return (key + i) % ht.M;
}
void CreateEmptyHashTable(HashTable& ht , int& n)
{
	cin >> ht.M;
	cin >> ht.Load;
	cin >> n;
	ht.current_size = 0;
	ht.table = new List[ht.M];
	for (int i = 0; i < ht.M; i++)
	{
		ht.table[i].pHead = NULL;
		ht.table[i].pTail = NULL;
	}
	
}

void Insert(HashTable& ht, int x)
{

	if (ht.current_size +1> ht.Load * ht.M)
		return;
	int HKey = Hash(ht, x);
	AddTail(ht.table[HKey], CreateNode(x));
	ht.current_size++;
}
void CreateHashTable(HashTable& ht, int n)
{
	for (int i = 0; i < n; i++)
	{
		int x;
		cin >> x;
		Insert(ht, x);
	}
}

void Search(HashTable& ht, int& m)
{
	cin >> m;
	for (int i = 0; i < m; i++)
	{
		int cnt = 1;
		int x;
		int flag = 0;
		cin >> x;
		int HKey = Hash(ht, x);
		Node* p = ht.table[HKey].pHead;
		while (p != NULL)
		{
			if (p->value == x)
			{
				cout << cnt << endl;
				flag = 1;
			}

			cnt++;
			p = p->pNext;
		}
		if(flag == 0)
		cout << "KHONG" << endl;

	}
}
int main()
{
	HashTable ht;
	int n;
	CreateEmptyHashTable(ht, n);
	 CreateHashTable(  ht,  n);
	 int m;

	 
	 Search( ht,  m);
	
	return 0;
}