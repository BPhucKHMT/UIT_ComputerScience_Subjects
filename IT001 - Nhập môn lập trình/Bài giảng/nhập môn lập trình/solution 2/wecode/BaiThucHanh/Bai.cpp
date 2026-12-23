
#include <iostream>
using namespace std;

// Cấu trúc của một node
struct NODE {
	int info;
	NODE* pNext;
};
typedef struct NODE Node;
// Cấu trúc của một DSLK
struct LIST {
	NODE* pHead;
	NODE* pTail;
};


void CreateEmptyList(LIST& l)
{
	l.pHead = l.pTail = NULL;
}

void AddTail(LIST& l, Node* p)
{


	if (l.pHead == NULL)
	{
		l.pHead = l.pTail = p;
	}
	else
	{
		l.pTail->pNext = p;
		l.pTail = p;
	}
}
Node* GetNode(int  x)
{

	Node* p = new Node;
	if (p == NULL)
		return NULL;
	p->info = x;
	p->pNext = NULL;
	return p;
}


void CreateList(LIST& l)
{
	while (1)
	{
		int x;
		cin >> x;
		if (x == -1)
			return;
		Node* p = new Node;
		p = GetNode(x);
		AddTail(l, p);
	}

}

bool isSorted(LIST L)
{
	if (L.pHead == NULL || L.pHead->pNext == NULL) {
		return 0;
	}

	Node* previous = L.pHead;
	Node* current = L.pHead->pNext;

	while (current != NULL) {
		if (current->info <= previous->info) {
			return false;
		}

		previous = current;
		current = current->pNext;
	}

	return true;
}

int main() {
    LIST L;

    CreateEmptyList(L);
    CreateList(L);

    cout << boolalpha << isSorted(L);

    return 0;
}

