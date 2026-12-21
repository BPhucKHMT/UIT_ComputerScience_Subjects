df#include <iostream>
#include <queue>
using namespace std;

struct TNODE {
    int key;
    TNODE* pLeft;
    TNODE* pRight;
};

typedef TNODE* TREE;


void CreateEmptyTree(TREE& T) {
    T = NULL;
}

TNODE* CreateTNode(int x) {
    TNODE* p = new TNODE;
    p->key = x;
    p->pLeft = NULL;
    p->pRight = NULL;
    return p;
}

int Insert(TREE& T, TNODE* p) {
    if (T) {
        if (T->key == p->key) return 0;
        if (T->key > p->key)
            return Insert(T->pLeft, p);
        return Insert(T->pRight, p);
    }
    T = p;
    return 1;
}

void CreateTree(TREE& T) {
    int x;
    do {
        cin >> x;
        if (x == -1) break;
        Insert(T, CreateTNode(x));
    } while (true);
}

int GetTreeHeight(TREE T) {
    if (T == NULL) {
        return 0;
    }
    int leftHeight = GetTreeHeight(T->pLeft);
    int rightHeight = GetTreeHeight(T->pRight);
    return max(leftHeight, rightHeight) + 1;
}

void FindNodesAtHighestLevel(TREE T, int currentLevel, int highestLevel, vector<int>& nodes) {
    if (T == NULL) {
        return;
    }
    if (currentLevel == highestLevel) {
        nodes.push_back(T->key);
    }
    FindNodesAtHighestLevel(T->pLeft, currentLevel + 1, highestLevel, nodes);
    FindNodesAtHighestLevel(T->pRight, currentLevel + 1, highestLevel, nodes);
}


void DeleteNode(TREE& T, int x) {
    if (T == NULL) {
        return;
    }
    if (x < T->key) {
        DeleteNode(T->pLeft, x);
    }
    else if (x > T->key) {
        DeleteNode(T->pRight, x);
    }
    else {
        if (T->pLeft == NULL && T->pRight == NULL) {
            delete T;
            T = NULL;
        }
        else if (T->pLeft == NULL) {
            TNODE* temp = T;
            T = T->pRight;
            delete temp;
        }
        else if (T->pRight == NULL) {
            TNODE* temp = T;
            T = T->pLeft;
            delete temp;
        }
        else {
            TNODE* temp = T->pRight;
            while (temp->pLeft != NULL) {
                temp = temp->pLeft;
            }
            T->key = temp->key;
            DeleteNode(T->pRight, temp->key);
        }
    }
}
int main() {
    TNODE* T;
    T = NULL;
    CreateTree(T);

   
  
    

    // Call the DeleteNode function to delete node with key 40
    DeleteNode(T, 40);
    return 0;
    