#include <iostream>
using namespace std;

// Doubly Linked List
struct DNode {
    int data;
    DNode* prev;
    DNode* next;

    DNode(int value) {
        data = value;
        prev = next = NULL;
    }
};

void insertDoubly(DNode*& head, int value) {
    DNode* newNode = new DNode(value);

    if (head == NULL) {
        head = newNode;
        return;
    }

    DNode* temp = head;

    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newNode;
    newNode->prev = temp;
}

int sizeDoubly(DNode* head) {
    int count = 0;

    while (head != NULL) {
        count++;
        head = head->next;
    }

    return count;
}

// Circular Linked List
struct CNode {
    int data;
    CNode* next;

    CNode(int value) {
        data = value;
        next = NULL;
    }
};

void insertCircular(CNode*& head, int value) {
    CNode* newNode = new CNode(value);

    if (head == NULL) {
        head = newNode;
        newNode->next = head;
        return;
    }

    CNode* temp = head;

    while (temp->next != head)
        temp = temp->next;

    temp->next = newNode;
    newNode->next = head;
}

int sizeCircular(CNode* head) {
    if (head == NULL)
        return 0;

    int count = 0;
    CNode* temp = head;

    do {
        count++;
        temp = temp->next;
    } while (temp != head);

    return count;
}

int main() {
    DNode* dHead = NULL;
    CNode* cHead = NULL;

    int n, value;

    cout << "Enter number of nodes in Doubly Linked List: ";
    cin >> n;

    cout << "Enter node values: ";
    for (int i = 0; i < n; i++) {
        cin >> value;
        insertDoubly(dHead, value);
    }

    cout << "Enter number of nodes in Circular Linked List: ";
    cin >> n;

    cout << "Enter node values: ";
    for (int i = 0; i < n; i++) {
        cin >> value;
        insertCircular(cHead, value);
    }

    cout << "\nSize of Doubly Linked List: "
         << sizeDoubly(dHead) << endl;

    cout << "Size of Circular Linked List: "
         << sizeCircular(cHead) << endl;

    // Free Doubly Linked List
    while (dHead != NULL) {
        DNode* temp = dHead;
        dHead = dHead->next;
        delete temp;
    }

    // Free Circular Linked List
    if (cHead != NULL) {
        CNode* temp = cHead->next;

        while (temp != cHead) {
            CNode* del = temp;
            temp = temp->next;
            delete del;
        }

        delete cHead;
    }

    return 0;
}
