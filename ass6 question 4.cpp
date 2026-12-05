#include <iostream>
#include <string>
using namespace std;

struct Node {
    char data;
    Node* prev;
    Node* next;

    Node(char value) {
        data = value;
        prev = next = NULL;
    }
};

void insertEnd(Node*& head, Node*& tail, char value) {
    Node* newNode = new Node(value);

    if (head == NULL) {
        head = tail = newNode;
        return;
    }

    tail->next = newNode;
    newNode->prev = tail;
    tail = newNode;
}

bool isPalindrome(Node* head, Node* tail) {
    if (head == NULL)
        return true;

    while (head != tail && head->prev != tail) {
        if (head->data != tail->data)
            return false;

        head = head->next;
        tail = tail->prev;
    }

    return true;
}

int main() {
    Node* head = NULL;
    Node* tail = NULL;
    string str;

    cout << "Enter string: ";
    cin >> str;

    for (char ch : str)
        insertEnd(head, tail, ch);

    cout << "Output: ";

    if (isPalindrome(head, tail))
        cout << "True";
    else
        cout << "False";

    while (head != NULL) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    return 0;
}
