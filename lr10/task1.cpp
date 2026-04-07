
#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

Node* first(int d) {
    Node* pv = new Node;
    pv->data = d;
    pv->next = nullptr;
    return pv;
}

void add(Node** pend, int d) {
    Node* pv = new Node;
    pv->data = d;
    pv->next = nullptr;
    (*pend)->next = pv;
    *pend = pv;
}

Node* findPrev(Node* pbeg, int key) {
    Node* prev = nullptr;
    Node* curr = pbeg;
    while (curr && curr->data != key) {
        prev = curr;
        curr = curr->next;
    }
    return prev;
}

bool remove(Node** pbeg, Node** pend, int key) {
    if (*pbeg == nullptr) return false;

    if ((*pbeg)->data == key) {
        Node* temp = *pbeg;
        *pbeg = (*pbeg)->next;
        delete temp;
        if (*pbeg == nullptr) *pend = nullptr;
        return true;
    }

    Node* prev = findPrev(*pbeg, key);
    if (prev == nullptr || prev->next == nullptr) return false;

    Node* curr = prev->next;
    prev->next = curr->next;
    if (curr == *pend) *pend = prev;
    delete curr;
    return true;
}

Node* insertAfter(Node* pbeg, Node** pend, int key, int d) {
    Node* curr = pbeg;
    while (curr && curr->data != key) curr = curr->next;
    if (!curr) return nullptr;

    Node* pv = new Node;
    pv->data = d;
    pv->next = curr->next;
    curr->next = pv;
    if (pv->next == nullptr) *pend = pv;
    return pv;
}

void printList(Node* pbeg) {
    Node* pv = pbeg;
    while (pv) {
        cout << pv->data << " ";
        pv = pv->next;
    }
    cout << endl;
}

int main() {
    Node* pbeg = first(1);
    Node* pend = pbeg;

    for (int i = 2; i <= 5; ++i) add(&pend, i);

    cout << "Initial list: ";
    printList(pbeg);

    insertAfter(pbeg, &pend, 2, 200);
    cout << "After inserting 200 after 2: ";
    printList(pbeg);

    remove(&pbeg, &pend, 5);
    cout << "After removing 5: ";
    printList(pbeg);

    // Clean up
    while (pbeg) {
        Node* temp = pbeg;
        pbeg = pbeg->next;
        delete temp;
    }
    return 0;
}