#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;

    Node(int value) {
        data = value;
        next = NULL;
    }
};

void insertEnd(Node*& head, int value) {
    Node* newNode = new Node(value);

    if (head == NULL) {
        head = newNode;
        return;
    }

    Node* temp = head;

    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newNode;
}

bool isCircular(Node* head) {
    if (head == NULL)
        return false;

    Node* slow = head;
    Node* fast = head;

    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;

        if (slow == fast) {
            slow = head;

            while (slow != fast) {
                slow = slow->next;
                fast = fast->next;
            }

            return slow == head;
        }
    }

    return false;
}

int main() {
    Node* head = NULL;
    int n, value, choice;

    cout << "Enter number of nodes: ";
    cin >> n;

    cout << "Enter node values: ";
    for (int i = 0; i < n; i++) {
        cin >> value;
        insertEnd(head, value);
    }

    cout << "Make list circular? (1 = Yes, 0 = No): ";
    cin >> choice;

    Node* tail = head;

    if (tail != NULL) {
        while (tail->next != NULL)
            tail = tail->next;

        if (choice == 1)
            tail->next = head;
    }

    cout << "Output: ";

    if (isCircular(head))
        cout << "True";
    else
        cout << "False";

    if (tail != NULL)
        tail->next = NULL;

    while (head != NULL) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    return 0;
}
