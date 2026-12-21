
#include <iostream>
#include <queue>
#include <cmath>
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

bool IsPerfectBinaryTree(TNODE* root) {
	if (root == nullptr) {
		return true;
	}

	queue<TNODE*> q;
	q.push(root);

	int currentLevelCount[1000];
	currentLevelCount[0] = 1;
	int vt = 0;
	bool isLeafLevel = false;

	while (!q.empty()) {
		
		TNODE* current = q.front();
		q.pop();
		if (current->pLeft == NULL && current->pRight ==NULL)
			isLeafLevel = true;
		if( (current->pLeft == NULL && current->pRight != NULL) || (current->pLeft != NULL && current->pRight == NULL))
			return false;

		if (current->pLeft != NULL) {
			q.push(current->pLeft);
		}
		if (current->pRight != NULL) {
			q.push(current->pRight);
		}

		currentLevelCount[vt]--;

		if (currentLevelCount[vt] == 0) {
			currentLevelCount[vt++] = q.size();
			if ( isLeafLevel == true && currentLevelCount[vt] != 0)
				return false;
		}
	}
	// bool isLastLevel = false;

	 /*  while (!q.empty()) {
		   TNODE* temp = q.front();
		   q.pop();

			if (temp->pLeft == NULL) {
				isLastLevel = true;

			}
			else {
				if (isLastLevel == false) {
					q.push(temp->pLeft);
				}
				else
					return 0;
			}

			 if (temp->pRight == NULL) {
				 isLastLevel = true;

			 }
			 else {
				 if (isLastLevel  == false) {
					 q.push(temp->pRight);
				 }
				 else
					 return 0;
			 }
		 }
   */

	return true;
}

//bool IsPerfectBinaryTree(TREE T) {
//	if (T == NULL) return true;
//	queue<TNODE*> q;
//	q.push(T);
//	bool isLeafLevel = false;
//	while (!q.empty()) {
//		int size = q.size();
//		while (size--) {
//			TNODE* node = q.front();
//			q.pop();
//			if (node->pLeft) {
//				if (isLeafLevel || node->pLeft->pLeft || node->pLeft->pRight)
//					return false;
//				q.push(node->pLeft);
//			}
//			if (node->pRight) {
//				if (isLeafLevel || node->pRight->pLeft || node->pRight->pRight)
//					return false;
//				q.push(node->pRight);
//			}
//			if (!node->pLeft || !node->pRight)
//				isLeafLevel = true;
//		}
//	}
//	return true;
//}

bool IsFullBinaryTree(TREE Root) {
	if (Root == NULL)
		return true;
	if((Root->pLeft != NULL && Root-> pRight == NULL) ||( Root-> pRight != NULL && Root->pLeft == NULL))
		return false;
	return IsFullBinaryTree(Root->pLeft);
	return IsFullBinaryTree(Root->pRight);
	
}
TNODE* SearchNode(TREE T, int x)
{
	if (T) {
		if (T->key == x) return T;
		if (T->key >x)
			return SearchNode(T->pLeft, x);
		return SearchNode(T->pRight, x);
	}
	return NULL;
}
bool isSubtree(TREE S, TREE T)
{
	if (S == NULL)
		return true;
	TNODE* temp = (SearchNode(T, S->key));
	if (temp == NULL)
		return false;
	else
	{
		queue <TNODE*> q1;
		queue <TNODE*>q2;
		q1.push(S);
		q2.push(temp);
		while (!q1.empty() && !q2.empty())
		{
			TNODE* temp1 = q1.front();
			TNODE* temp2 = q2.front();
			q1.pop();
			q2.pop();
			if (temp1->key != temp2->key)
				return false;

			if (temp1->pLeft != NULL)
				q1.push(temp1->pLeft);
			if (temp1->pRight != NULL)
				q1.push(temp1->pRight);

			if (temp2->pLeft != NULL)
				q2.push(temp2->pLeft);
			if (temp2->pRight != NULL)
				q2.push(temp2->pRight);
		}
		if (!q1.empty() || !q2.empty())
			return false;

	}
	return true;
}




int main() {
	TNODE* S, * T;
	S = NULL; T = NULL;

	CreateTree(S);
	CreateTree(T);

	cout << boolalpha << isSubtree(S, T);
	
	return 0;
}

