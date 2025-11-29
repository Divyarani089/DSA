#include <iostream>
using namespace std;

// Node of Doubly Linked List
struct Node {
    int data;
    Node* prev;
    Node* next;

    Node(int x) {
        data = x;
        prev = next = NULL;
    }
};

// Class for Doubly Linked List
class DoublyLL {
public:
    Node* head;

    DoublyLL() {
        head = NULL;
    }

    // Insert at end
    void insertEnd(int value) {
        Node* newNode = new Node(value);

        if (head == NULL) {
            head = newNode;
            return;
        }

        Node* temp = head;
        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
        newNode->prev = temp;
    }

    // Display the list
    void display() {
        Node* temp = head;
        while (temp != NULL) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    // Bubble Sort on Doubly Linked List
    void bubbleSort() {
        if (!head)
            return;

        bool swapped;
        Node* ptr;

        do {
            swapped = false;
            ptr = head;

            while (ptr->next != NULL) {
                if (ptr->data > ptr->next->data) {
                    // Swap data only
                    int temp = ptr->data;
                    ptr->data = ptr->next->data;
                    ptr->next->data = temp;

                    swapped = true;
                }
                ptr = ptr->next;
            }
        } while (swapped);
    }
};

// Main function
int main() {
    DoublyLL dll;
    int n, value;

    cout << "Enter number of elements: ";
    cin >> n;

    cout << "Enter elements:\n";
    for (int i = 0; i < n; i++) {
        cin >> value;
        dll.insertEnd(value);
    }

    cout << "\nOriginal Doubly Linked List: ";
    dll.display();

    dll.bubbleSort();

    cout << "Sorted Doubly Linked List (Bubble Sort): ";
    dll.display();

    return 0;
}

