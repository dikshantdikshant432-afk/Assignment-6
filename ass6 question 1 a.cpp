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

class CircularLinkedList {
    Node* head;

public:
    CircularLinkedList() {
        head = NULL;
    }

    void insertBeginning(int value) {
        Node* newNode = new Node(value);

        if (head == NULL) {
            head = newNode;
            newNode->next = head;
            return;
        }

        Node* temp = head;

        while (temp->next != head)
            temp = temp->next;

        newNode->next = head;
        temp->next = newNode;
        head = newNode;
    }

    void insertEnd(int value) {
        if (head == NULL) {
            insertBeginning(value);
            return;
        }

        Node* newNode = new Node(value);
        Node* temp = head;

        while (temp->next != head)
            temp = temp->next;

        temp->next = newNode;
        newNode->next = head;
    }

    void insertBefore(int target, int value) {
        if (head == NULL) {
            cout << "List is empty\n";
            return;
        }

        if (head->data == target) {
            insertBeginning(value);
            return;
        }

        Node* temp = head;

        while (temp->next != head &&
               temp->next->data != target)
            temp = temp->next;

        if (temp->next == head) {
            cout << "Node not found\n";
            return;
        }

        Node* newNode = new Node(value);
        newNode->next = temp->next;
        temp->next = newNode;
    }

    void insertAfter(int target, int value) {
        if (head == NULL) {
            cout << "List is empty\n";
            return;
        }

        Node* temp = head;

        do {
            if (temp->data == target) {
                Node* newNode = new Node(value);
                newNode->next = temp->next;
                temp->next = newNode;
                return;
            }

            temp = temp->next;

        } while (temp != head);

        cout << "Node not found\n";
    }

    void deleteSpecific(int value) {
        if (head == NULL) {
            cout << "List is empty\n";
            return;
        }

        if (head->data == value) {
            if (head->next == head) {
                delete head;
                head = NULL;
                return;
            }

            Node* last = head;

            while (last->next != head)
                last = last->next;

            Node* temp = head;
            head = head->next;
            last->next = head;
            delete temp;
            return;
        }

        Node* temp = head;

        while (temp->next != head &&
               temp->next->data != value)
            temp = temp->next;

        if (temp->next == head) {
            cout << "Node not found\n";
            return;
        }

        Node* del = temp->next;
        temp->next = del->next;
        delete del;
    }

    void search(int value) {
        if (head == NULL) {
            cout << "List is empty\n";
            return;
        }

        Node* temp = head;
        int position = 1;

        do {
            if (temp->data == value) {
                cout << "Node found at position: "
                     << position << endl;
                return;
            }

            temp = temp->next;
            position++;

        } while (temp != head);

        cout << "Node not found\n";
    }

    void display() {
        if (head == NULL) {
            cout << "List is empty\n";
            return;
        }

        Node* temp = head;

        do {
            cout << temp->data << " -> ";
            temp = temp->next;
        } while (temp != head);

        cout << "HEAD\n";
    }

    ~CircularLinkedList() {
        while (head != NULL)
            deleteSpecific(head->data);
    }
};

int main() {
    CircularLinkedList list;
    int choice, value, target;

    do {
        cout << "\n--- CIRCULAR LINKED LIST ---\n";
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
