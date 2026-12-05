#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;

    Node(int value) {
        data = value;
        prev = next = NULL;
    }
};

class DoublyLinkedList {
    Node* head;

public:
    DoublyLinkedList() {
        head = NULL;
    }

    void insertBeginning(int value) {
        Node* newNode = new Node(value);

        newNode->next = head;

        if (head != NULL)
            head->prev = newNode;

        head = newNode;
    }

    void insertEnd(int value) {
        if (head == NULL) {
            insertBeginning(value);
            return;
        }

        Node* newNode = new Node(value);
        Node* temp = head;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
        newNode->prev = temp;
    }

    void insertBefore(int target, int value) {
        Node* temp = head;

        while (temp != NULL && temp->data != target)
            temp = temp->next;

        if (temp == NULL) {
            cout << "Node not found\n";
            return;
        }

        if (temp == head) {
            insertBeginning(value);
            return;
        }

        Node* newNode = new Node(value);

        newNode->prev = temp->prev;
        newNode->next = temp;

        temp->prev->next = newNode;
        temp->prev = newNode;
    }

    void insertAfter(int target, int value) {
        Node* temp = head;

        while (temp != NULL && temp->data != target)
            temp = temp->next;

        if (temp == NULL) {
            cout << "Node not found\n";
            return;
        }

        Node* newNode = new Node(value);

        newNode->next = temp->next;
        newNode->prev = temp;

        if (temp->next != NULL)
            temp->next->prev = newNode;

        temp->next = newNode;
    }

    void deleteSpecific(int value) {
        Node* temp = head;

        while (temp != NULL && temp->data != value)
            temp = temp->next;

        if (temp == NULL) {
            cout << "Node not found\n";
            return;
        }

        if (temp == head)
            head = temp->next;

        if (temp->prev != NULL)
            temp->prev->next = temp->next;

        if (temp->next != NULL)
            temp->next->prev = temp->prev;

        delete temp;
    }

    void search(int value) {
        Node* temp = head;
        int position = 1;

        while (temp != NULL) {
            if (temp->data == value) {
                cout << "Node found at position: "
                     << position << endl;
                return;
            }

            temp = temp->next;
            position++;
        }

        cout << "Node not found\n";
    }

    void display() {
        if (head == NULL) {
            cout << "List is empty\n";
            return;
        }

        Node* temp = head;

        cout << "NULL <-> ";

        while (temp != NULL) {
            cout << temp->data << " <-> ";
            temp = temp->next;
        }

        cout << "NULL\n";
    }

    ~DoublyLinkedList() {
        while (head != NULL)
            deleteSpecific(head->data);
    }
};

int main() {
    DoublyLinkedList list;
    int choice, value, target;

    do {
        cout << "\n--- DOUBLY LINKED LIST ---\n";
        cout << "1. Insert at beginning\n";
        cout << "2. Insert at end\n";
        cout << "3. Insert before a node\n";
        cout << "4. Insert after a node\n";
        cout << "5. Delete specific node\n";
        cout << "6. Search a node\n";
        cout << "7. Display\n";
        cout << "8. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter value: ";
                cin >> value;
                list.insertBeginning(value);
                break;

            case 2:
                cout << "Enter value: ";
                cin >> value;
                list.insertEnd(value);
                break;

            case 3:
                cout << "Enter target node: ";
                cin >> target;
                cout << "Enter new value: ";
                cin >> value;
                list.insertBefore(target, value);
                break;

            case 4:
                cout << "Enter target node: ";
                cin >> target;
                cout << "Enter new value: ";
                cin >> value;
                list.insertAfter(target, value);
                break;

            case 5:
                cout << "Enter value to delete: ";
                cin >> value;
                list.deleteSpecific(value);
                break;

            case 6:
                cout << "Enter value to search: ";
                cin >> value;
                list.search(value);
                break;

            case 7:
                list.display();
                break;

            case 8:
                cout << "Exiting program\n";
                break;

            default:
                cout << "Invalid choice\n";
        }

    } while (choice != 8);

    return 0;
}
