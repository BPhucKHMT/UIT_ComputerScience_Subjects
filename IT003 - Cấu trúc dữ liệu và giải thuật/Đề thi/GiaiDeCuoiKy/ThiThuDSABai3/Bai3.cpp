#include <iostream>
#include <cmath>
using namespace std;
struct Diem {
	float x;
	float y;
	float z;
};
typedef struct Diem DIEM;

struct Node {
	Diem a;
	Node* pNext;

};
typedef struct Node NODE;

struct List {
	Node* pHead;
	Node* pTail;
};
typedef struct List LIST;

NODE* CreateNode(Diem aa)
{
	Node* p = new Node;
	p->a = aa;
	p->pNext = NULL;
	return p;
}

void Init(List& L)
{
	L.pHead = L.pTail = NULL;
}

void AddTail(LIST& l, Node* p)
{
	if (l.pHead == NULL && l.pTail == NULL)
		l.pHead = l.pTail = p;
	else
	{
		l.pTail->pNext = p;
		l.pTail = p;
	}
}

bool operator == (Diem a, Diem b)
{
	if (a.x == b.x && a.y == b.y && a.z == b.z)
		return 1;
	return 0;
}

int Search(LIST L, Diem b)
{
	int cnt = 0;
	Node* p = L.pHead;
	while (p != NULL)
	{
		if (p->a == b)
			return cnt;
		p = p->pNext;
		cnt++;
	}
	return -1;
}

void run()
{
	List L;
	Init(L);
	int n;
	cin >> n;
	for (int i = 0; i < n; i++)
	{
		Diem a;
		cin >> a.x >> a.y >> a.z;
		Node* p = CreateNode(a);
		AddTail(L, p);
		
	}
	int m;
	cin >> m;
	for (int i = 0; i < m; i++)
	{
		Diem b;
		cin >> b.x >> b.y >> b.z;
		if (Search(L, b) != -1)
			cout << Search(L,b) << endl;
		else
			cout << "KHONG" << endl;
	}

}

int main()
{
	run();
	return 0;
}