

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
    for (int i = 0; i < TableSize; i++)
    {
        H[i] = NULL;
       
     
    }
    n = 0; // số nút hiện có khởi động bằng 0
}

bool IsEmpty(HASHTABLE& H, int CurrentSize) {
	return CurrentSize == 0 ? true : false;
}

bool IsFull(HASHTABLE& H, int CurrentSize) {
	return CurrentSize == TableSize ? true : false;
}

void CreateHashTable(HASHTABLE& H, int& CurrentSize)
{
    cin >> M;
    cin >> TableSize;
    Initialize(H, CurrentSize);

    int x;

    while (1)
    {
        cin >> x;
        if (x == -1)
            return;
       
        int HashKey = HF( x);
        int i = 0;
        while (HashKey < TableSize &&   H[HashKey] != NULL)
        {
            
			HashKey = HF_LinearProbing(x, i);
            i++;
		}
        
        if (H[HashKey] == NULL)
        {
            H[HashKey] = new NODE;
            H[HashKey]->key = x;
        }
        
        CurrentSize++;
    }
}



void Traverse(HASHTABLE H, int CurrentSize) {
    
    
    for (int i = 0; i < TableSize; i++) {
       
        if (H[i] == NULL)
        {
           cout << endl << i << " " << "--> " << -1;
        }
        else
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
