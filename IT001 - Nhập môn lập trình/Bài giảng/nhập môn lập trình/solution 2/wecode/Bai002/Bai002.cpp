#include <iostream>
#include <iomanip>
using namespace std;

struct Node {
	int data;
	Node* pNext;
};
typedef struct Node NODE;

struct List {
	Node* pHead;
	Node* pTail;
};

void Init(List& l)
{
	l.pHead = l.pTail = NULL;
}

bool IsEmpty(List l)
{
	if (l.pHead  == NULL)
		return 1;
	return 0;
}

Node* GetNode(int x)
{
	Node* p = new NODE;
	if (p == NULL)
		return NULL;
		p->data = x;
		p->pNext = NULL;
	
	return p;
}

void AddTail(List& l, Node* p)
{
	if (l.pHead == NULL )
	{
		l.pHead = l.pTail = p;
	}
	else
	{
		l.pTail->pNext = p;
		l.pTail = p;
	}
}

void AddHead(List& l, Node* p)
{
	if (l.pHead == NULL)
	{
		l.pHead = l.pTail = p;
	}
	else
	{
		p->pNext = l.pHead;
		l.pHead = p;
	}
}

int CountNode(List l)
{
	int cnt = 0;
	for (auto it = l.pHead; it != NULL; it = it->pNext)
		cnt++;
	return cnt;
}

void AddMid(List& l, int k , int x)
{
	int cnt = CountNode(l);
	Node* p = GetNode(x);
	if (k <= 0 || k > cnt + 1)
		return;
	if (IsEmpty(l) || k == 1)
		AddHead(l,p);
	else if (k == cnt + 1)
		AddTail(l , p);
	else {
		Node* temp = l.pHead;
		for (int i = 1; i < k-1; i++)
		{
			temp = temp->pNext;
		}
		p->pNext = temp->pNext;
		temp->pNext = p;
	}

	
}
void Partition(List&, List&, List&, Node*& pivot);
void Join(List&, List&, List&, Node*);

void QuickSort(List &L)
{
	List L1, L2;
	Init(L1);
	Init(L2);
	Node* pivot ;
	Partition(L, L1,  L2 , pivot);
	if (L1.pHead != L1.pTail)
		QuickSort(L1);
	if (L2.pHead != L2.pTail)
		QuickSort(L2);
	Join(L1,L2,L,pivot);

}


Node* SeparateHead(List& l)
{
	Node* p = l.pHead;
	if (p == NULL)
		return NULL;
	else
	{
		l.pHead = l.pHead->pNext;
		if (l.pHead == NULL)
		l.pTail = NULL;
	}
	p->pNext = NULL;
	return p;
}

void Partition(List& l, List& l1, List& l2, Node*& Pivot)
{
	if (l.pHead == NULL)
		return;
	Pivot = SeparateHead(l);
	Node* p;
	while (l.pHead != NULL)
	{
		p = SeparateHead(l);
		if (p->data <= Pivot->data)
			AddTail(l1, p);
		else
			AddTail(l2, p);
	}
}

void Join(List& l1, List& l2, List& l, Node* Pivot)
{
	Node* p;
	while (l2.pHead != NULL)
	{
		p = SeparateHead(l2);
		AddTail(l, p);
		//l2.pHead = l2.pHead->pNext;

	}
	AddTail(l, Pivot);

	while (l1.pHead != NULL)
	{
		p = SeparateHead(l1);
		AddTail(l, p);
	}
}
int main()
{
	List l;
	Init(l);
	for (int i = 0; i <= 9; i++)
	{
		Node* p = GetNode(i);
		AddTail(l, p);
 }

	QuickSort(l);
	Node* p = l.pHead;
	
	while (p != NULL)
	{
		cout << p->data << " ";
		p = p->pNext;
	}
	cout << endl;
	
	return 0;
}