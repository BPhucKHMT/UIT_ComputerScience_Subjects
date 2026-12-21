
#include <iostream>
#include <iomanip>
using namespace std;
#define M 100

struct NODE {
    int key;
    NODE* pNext;
};
// Khai báo kiểu con trỏ chỉ node
typedef NODE* NODEPTR;
typedef NODEPTR HASHTABLE[M];

NODE* CreateNode(int x) {
    NODE* p;
    p = new NODE;
    p->key = x;
    p->pNext = NULL;
    return p;
}
void AddTail(NODE*& head, int x) {
    NODE* p = CreateNode(x);
    if (head == NULL) head = p;
    else {
        NODE* i = head;
        while (i->pNext != NULL) {
            i = i->pNext;
        }
        i->pNext = p;
    }
}

int HF(int numbucket, int key) { return key % numbucket; }

void Initialize(HASHTABLE H, int& n) {
    for (int i = 0; i < M; i++)
    {
        H[i]->key = -1;
        H[i]->pNext = NULL;
    }
    n = 0; // số nút hiện có khởi động bằng 0
}

void CreateHashTale(HASHTABLE H, int n)
{
    Initialize(H, n);
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        int x;
        cin >> x;
        if (x == -1)
            break;
        int HashKey = HF(n, x);
        AddTail(H[HashKey], x);
    }
}

void TraverseHASHTABLE(HASHTABLE H, int i) {
    NODEPTR p = H[i];
    while (p != NULL) {
        cout << p->key << "-->";
        p = p->pNext;
    }
}

void Traverse(HASHTABLE H, int n) {
    for (int i = 0; i < n; i++) {
        cout << endl;
        TraverseHASHTABLE(H, i);
    }
}

int Search(HASHTABLE H, int n, int x)
{
    int HashKey = HF(n, x);
    NODE* p = H[HashKey];
    if (p == NULL)
        return -1;
    while (p != NULL && p->key != x)
        p = p->pNext;
    return 1;

}
int main() {
    HASHTABLE H;
    int numbucket;
    int x;

    CreateHashTale(H, numbucket);
    Traverse(H, numbucket);

    cin >> x;
    int i = Search(H, numbucket, x);
    cout << endl;
    if (i == -1)
        cout << x << " not found.";
    else
        cout << x << " found in bucket " << i << ".";
    return 0;
}
