

#include <iostream>
using namespace std;

#define MAXTABLESIZE 10000

struct NODE {
    int key;
};
typedef NODE* HASHTABLE[MAXTABLESIZE];
typedef NODE* NODEPTR;

int TableSize;
int M;

int HF(int key) {
    return key % M;
}
int HF_LinearProbing(int key, int i) {
    return (HF(key) + i) % TableSize;
}

NODE* CreateNode(int x) {
    NODE* p;
    p = new NODE;
    p->key = x;
    return p;
}



void Initialize(HASHTABLE& H, int& n) {
    for (int i = 0; i < MAXTABLESIZE; i++)
    {
        H[i] = NULL;
    }
    n = 0; // số nút hiện có khởi động bằng 0
}

void CreateHashTable(HASHTABLE& H, int& n)
{
    Initialize(H, n);
    cin >> n;
    int x;

    while (1)
    {
        cin >> x;
        if (x == -1)
            return;
        int HashKey = HF( x);
        if (H[HashKey]->key != -1)
        {
            int i = 0;
            int HashKey1 = HF_LinearProbing(x, i);
            while (H[HashKey1]->key != -1)
            {
                i++;
                HashKey1 = HF_LinearProbing(x, i);
            }
            HashKey = HashKey1;
        }
        H[HashKey]->key = x;
    }
}



void Traverse(HASHTABLE H, int n) {
    for (int i = 0; i < n; i++) {
        cout << endl << i << " " << "--> " << H[i]->key;
       
    }
}


int main() {
    HASHTABLE H;
    int CurrentSize;

    CreateHashTable(H, CurrentSize);
    Traverse(H, CurrentSize);

    return 0;
}
