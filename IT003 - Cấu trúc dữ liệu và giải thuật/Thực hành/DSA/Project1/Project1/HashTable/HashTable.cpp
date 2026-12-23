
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

void Initialize(HASHTABLE &H , int&n) {
    for (int i = 0; i < M; i++)
    {
        H[i] = NULL;
    }
   n  = 0; // số nút hiện có khởi động bằng 0
}

void CreateHashTable(HASHTABLE &H, int& n)
{
    Initialize(H, n);
    cin >> n;
    int x;
    
    while(1)
    {
        cin >> x;
        if (x == -1)
            return;
        int HashKey = HF(n, x);
        AddTail(H[HashKey], x);
    }
}

void TraverseHASHTABLE(HASHTABLE H, int i) {
    NODEPTR p =  H[i];
    while (p != NULL) {
        cout << "--> " << p->key <<" ";
        p = p->pNext;
    }

}

void Traverse(HASHTABLE H, int n) {
    for (int i = 0; i < n; i++) {
        cout <<endl<< i<<" ";
        TraverseHASHTABLE(H,i);

    }
}

int Search(HASHTABLE H, int n, int x)
{
    	int HashKey = HF(n, x);
	NODEPTR p = H[HashKey];
    while (p != NULL)
    {
		if (p->key == x)
			return HashKey;
		p = p->pNext;
	}
	return -1;
}
int main() {
    HASHTABLE H;
    int numbucket;
    int x;

    CreateHashTable(H, numbucket);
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
