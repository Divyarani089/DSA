#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;

    Node(int x) {
        data = x;
        next = NULL;
    }
};

// Insert at end
void insertEnd(Node*& head, int val) {
    Node* newNode = new Node(val);

    if (head == NULL) {
        head = newNode;
        return;
    }

    Node* temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newNode;
}

// Display list
void display(Node* head) {
    Node* temp = head;
    while (temp != NULL) {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;
}

// Function to split the list into Front and Back halves
void frontBackSplit(Node* source, Node*& frontRef, Node*& backRef) {
    if (source == NULL || source->next == NULL) {
        // Length < 2
        frontRef = source;
        backRef = NULL;
        return;
    }

    Node* slow = source;
    Node* fast = source->next;

    // Move fast by 2 steps, slow by 1 step
    while (fast != NULL) {
        fast = fast->next;
        if (fast != NULL) {
            slow = slow->next;
            fast = fast->next;
        }
    }

    // slow is at midpoint
    frontRef = source;
    backRef = slow->next;
    slow->next = NULL;  // break the list
}

int main() {
    Node* head = NULL;

    int n, value;
    cout << "Enter number of elements: ";
    cin >> n;

    cout << "Enter list elements:\n";
    for (int i = 0; i < n; i++) {
        cin >> value;
        insertEnd(head, value);
    }

    cout << "\nOriginal List: ";
    display(head);

    Node* front = NULL;
    Node* back = NULL;

    frontBackSplit(head, front, back);

    cout << "\nFront List: ";
    display(front);

    cout << "Back List: ";
    display(back);

    return 0;
}

