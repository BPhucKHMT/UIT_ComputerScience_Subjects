#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>
#include <set>
#include <algorithm>
#include <vector>
using namespace std;
struct NODE {
    int info;
    NODE* pNext;
};
typedef struct NODE Node;

struct LIST {

    Node* pHead;
    Node* pTail;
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

Node* GetNode(int x)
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

bool isSorted(LIST L)
{
    if (L.pHead == nullptr || L.pHead->pNext == nullptr) {
        return true;
    }

    Node* previous = L.pHead;
    Node* current = L.pHead->pNext;

    while (current != nullptr) {
        if (current->info < previous->info) {
            return false;
        }

        previous = current;
        current = current->pNext;
    }

    return true;
}


}
int main()
{
    LIST L;
    CreateEmptyList(L);
    CreateList(L);

    bool sorted = isSorted(L);
    cout << boolalpha << sorted << endl;

    return 0;
}