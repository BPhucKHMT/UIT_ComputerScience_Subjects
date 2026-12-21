
#include <iostream>
using namespace std;

// Cấu trúc của một node
struct NODE {
	int info;
	NODE* pNext;
};
// Cấu trúc của một DSLK
struct LIST {
	NODE* pHead;
	NODE* pTail;
};

typedef struct NODE Node; 
void CreateEmptyList( LIST& l)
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
			break;
		Node* p = new Node;
		p = GetNode(x);
		AddTail(l, p);
	}

}





void PrintList(LIST L) {
	NODE* p;

	if (L.pHead == NULL)
		cout << "Empty List.";
	else {
		p = L.pHead;
		while (p) {
			cout << p->info << " ";
			p = p->pNext;
		}
	}
	cout << endl;
}

NODE* SeparateHead(LIST& L) {
	NODE* p = L.pHead;
	if (p == NULL) return NULL;
	L.pHead = L.pHead->pNext;
	if (L.pHead == NULL) L.pTail = NULL;
	p->pNext = NULL;
	return p;
}
void Merge_Partition(LIST& L, LIST& L1, LIST& L2)
{
	NODE* p;
	CreateEmptyList(L1);
	CreateEmptyList(L2);
	while (L.pHead) {
		p = SeparateHead(L);
		AddTail(L1, p);
		if (L.pHead) {
			p = SeparateHead(L);
			AddTail(L2, p);
		}
	}
}

int main() {
	LIST L, L1, L2;

	CreateEmptyList(L);
	CreateList(L);

	Merge_Partition(L, L1, L2);

	PrintList(L1);
	PrintList(L2);
	PrintList(L);

	return 0;
}
