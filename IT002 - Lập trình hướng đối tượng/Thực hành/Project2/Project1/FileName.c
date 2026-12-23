#include <iostream>
using namespace std;
struct Node {
    int id;
    Node* next;
    Node(int val) {
        id = val;
        next = 0;
    }
};

struct List {
    Node* head;
    List() {
        head = 0;
    }
    void add(int id) {
        if (head == 0 || id < head->id) {
            Node* p = new Node(id);
            p->next = head;
            head = p;
            return;
        }
        Node* p = head;
        while (p->next && p->next->id < id) {
            p = p->next;
        }
        if (p->id == id || (p->next && p->next->id == id)) {
            return;
        }
        Node* p1 = new Node(id);
        p1->next = p->next;
        p->next = p1;
    }
    int tim_vi_tri(int id) {
        Node* p = head;
        int tmp = 1;
        while (p != 0 && p->id < id) {
            if (p->id == id) {
                return tmp;
            }
            p = p->next;
            tmp++;
        }
        return 0;
    }
};

int main() {
    List list;
    int a, b;
    while (true) {
        cin >> a;
        if (a == 0) break;
        cin >> b;
        if (a == 1) {
            list.add(b);
        }
        else if (a == 2) {
            int vt = list.tim_vi_tri(b);
            cout << vt << endl;
        }
    }
    return 0;
}