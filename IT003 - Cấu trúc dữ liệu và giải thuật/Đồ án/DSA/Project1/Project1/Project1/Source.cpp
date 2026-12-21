



#include <iostream>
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




void CountNode(TREE T , int& count)
{
	if (T != NULL) {
		CountNode(T->pLeft, count);
		count++;
		CountNode(T->pRight, count);
	}
}

TNODE* FindMax(TREE T)
{
	if (T ->pRight == NULL)
	{
		return T;
	}
	else
	{
		FindMax(T->pRight);
	}
}




TNODE* Search(TREE T, int x) {
    if (T == NULL || T->key == x) {
        return NULL;
    }
    if ((T->pLeft != NULL && T->pLeft->key == x) || (T->pRight != NULL && T->pRight->key == x)) {
        return T;
    }
    if (T->key > x) {
        return Search(T->pLeft, x);
    }
    return Search(T->pRight, x);
}

void FindParent(TREE T, int x)
{
	if (T == NULL) {
		cout << "Empty  Tree.";
		return;
	}

	TNODE* p = Search(T, x);
	if (T->key == x)
	{
		cout << x << " has no parent.";
		return;
	}
	if (p != NULL)
		cout << p->key << " is parent of " << x << ".";
	else {
		cout << "Not found "<<x<<".";
	}
}

int CountLeaf(TREE T)
{
	if (T == NULL)
	{
		return 0;
	}
	if (T->pLeft == NULL && T->pRight == NULL)
	{
		return 1;
	}
	return CountLeaf(T->pLeft) + CountLeaf(T->pRight);
}

void CountLeaf(TREE T, int& count)
{
	if (T != NULL) {
		CountLeaf(T->pLeft, count);
		if (T->pLeft == NULL && T->pRight == NULL)
			count++;
		CountLeaf(T->pRight, count);
	}
}

TNODE* SearchbyQueue(TREE T,  int x)
{
	if (T == NULL || T->key == x) {
		return NULL;
	}
	queue <TNODE*> q;
	TNODE* p = T;
	q.push(p);
	while (!q.empty())
	{
		TNODE* temp = q.front();
		q.pop();
		if ((temp->pLeft != NULL && temp->pLeft->key == x) || (temp->pRight != NULL && temp->pRight->key == x)) {
			return temp;
		}
		if( temp->pLeft != NULL) 
			q.push(temp->pLeft);
		if(temp->pRight != NULL)
		q.push(temp->pRight);
	}
	if( q.empty()) return NULL;
}

void PrintParent(TREE T, int x)
{
	if (T == NULL) {
		cout << "Empty  Tree.";
		return;
	}

	TNODE* p = SearchbyQueue(T, x);
	if (T->key == x)
	{
		cout << x << " has no parent.";
		return;
	}
	if (p != NULL)
		cout << p->key << " is parent of " << x << ".";
	else {
		cout << "Not found " << x << ".";
	}
}

//void PrintTreeBFS(TNODE* root) {
//	if (root == NULL) {
//		cout << "Empty Tree." << endl;
//		return;
//	}
//
//	queue<TNODE*> q;
//	q.push(root);
//
//	while (!q.empty()) {
//		int levelSize = q.size();
//		for (int i = 0; i < levelSize; i++) {
//			TNODE* current = q.front();
//			q.pop();
//			cout << current->key << " ";
//
//			if (current->pLeft != NULL) {
//				q.push(current->pLeft);
//			}
//			if (current->pRight != NULL) {
//				q.push(current->pRight);
//			}
//		}
//		cout << endl;
//	}
//}

void PrintTreeBFS(TNODE* root) {
	if (root == NULL) {
		cout << "Empty Tree." << endl;
		return;
	}

	queue<TNODE*> q;
	q.push(root);

	int currentLevelCount = 1; 

	while (!q.empty()) {
		TNODE* current = q.front();
		q.pop();
		cout << current->key << " ";

		if (current->pLeft != NULL) {
			q.push(current->pLeft);
		}
		if (current->pRight != NULL) {
			q.push(current->pRight);
		}

		currentLevelCount--;

		if (currentLevelCount == 0) {
			cout << endl;
			currentLevelCount = q.size(); 
		}
	}


int main() {
	TNODE* T; //hay: TNODE* T;
	T = NULL; // Khoi tao cay T rong, or: CreateEmptyTree(T)
	CreateTree(T);
	PrintTreeBFS(T);
	return 0;
}
