#include <iostream>
#include <queue>
using namespace std;

struct TNODE {
	int key;
	TNODE* pLeft;
	TNODE* pRight;
};
typedef TNODE* TREE;

// Function to create a new node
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
	TNODE* p = new TNODE; //cấp phát vùng nhớ động
	p->key = x; //gán trường dữ liệu của node = x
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




// Function to perform breadth-first search traversal of the binary search tree
void PrintTreeBFS(TNODE* root) {
	if (root == NULL) {
		cout << "Empty Tree." << endl;
		return;
	}

	queue<TNODE*> q;
	q.push(root);

	while (!q.empty()) {
		int levelSize = q.size();
		for (int i = 0; i < levelSize; i++) {
			TNODE* current = q.front();
			q.pop();
			cout << current->key << " ";

			if (current->pLeft != NULL) {
				q.push(current->pLeft);
			}
			if (current->pRight != NULL) {
				q.push(current->pRight);
			}
		}
		cout << endl;
	}
}

int main() {
	TNODE* T; //hay: TNODE* T;
	T = NULL; // Khoi tao cay T rong, or: CreateEmptyTree(T)
	CreateTree(T);
	PrintTreeBFS(T);
	return 0;
}
