#include <iostream>
using namespace std;

struct Node {
	int key;
	Node* pNext;
};
typedef Node NODE;

struct List {
	Node* pHead;
	Node* pTail;
};
typedef struct List LIST;

Node* CreateNode(int x )
{
	Node* p = new Node;
	p->key = x;
	p->pNext = NULL;
	return p;
}

void CreateEmptyList(List& L) {
	L.pHead = L.pTail = NULL;
}

void AddTail(List& L, Node* p)
{
	if (L.pHead == NULL && L.pTail == NULL)
	{
		L.pHead = L.pTail = p;
	}
	else
	{
		L.pTail->pNext = p;
		L.pTail = p;
	}
}

void CreateList_AddTail(List& l) {
	int x;
	cin >> x;
	while (x != -1)
	{
		Node* p = CreateNode(x);
		AddTail(l, p);
		cin >> x;
	}
}

LIST Join(LIST l1, LIST l2)
{
	List temp;  CreateEmptyList(temp);
	Node* p = l1.pHead;
	while (p != NULL)
	{
		AddTail(temp, CreateNode(p->key));
		p=p->pNext;
	}
	p = l2.pHead;
	while (p != NULL)
	{
		AddTail(temp, CreateNode(p->key));
		p = p->pNext;
	}

	return temp;
}

void Edit(LIST& l, int x, int y)
{
	if (l.pHead == NULL && l.pTail == NULL)
		return;
	Node* p = l.pHead;
	while (p != NULL)
	{
		if (p->key == x)
			p->key = y;
		p = p->pNext;
	}
}

void PrintList(Node*p)
{
	//Node* p = l.pHead;
	if (p == NULL)
		cout << "Empty List.";
	while (p != NULL)
	{
		cout << p->key << " ";
		p = p->pNext;

	}
	cout << endl;
}


int main() {
	LIST L, L1, L2;
	int X, Y;
	CreateEmptyList(L1);
	CreateEmptyList(L2);

	CreateList_AddTail(L1);
	CreateList_AddTail(L2);

	L = Join(L1, L2);
	cin >> X >> Y;
	Edit(L, X, Y);

	PrintList(L1.pHead);
	PrintList(L2.pHead);
	PrintList(L.pHead);

	return 0;
}
