#include <iostream>
#include <string>
using namespace std;

struct Node {
    string customerName;
    Node* next;
};

class CallQueue {
    Node* front = NULL;
    Node* rear = NULL;

public:
    bool isEmpty() {
        return front == NULL;
    }

    void enqueue(const string& name) {
        Node* newNode = new Node();
        newNode->customerName = name;
        newNode->next = NULL;

        if (rear == NULL) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        cout << "Customer " << name << " added to the queue.\n";
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "No calls in the queue. Waiting for customers...\n";
            return;
        }
        Node* temp = front;
        cout << "Serving customer: " << front->customerName << endl;
        front = front->next;
        if (front == NULL) rear = NULL;
        delete temp;
    }

    void display() {
        if (isEmpty()) {
            cout << "No calls in the queue.\n";
            return;
        }
        cout << "Customers waiting in queue:\n";
        Node* temp = front;
        while (temp != NULL) {
            cout << temp->customerName << " -> ";
            temp = temp->next;
        }
        cout << "NULL\n";
    }
};

int main() {
    CallQueue callQueue;
    int choice;
    string name;

    do {
        cout << "\n--- Call Center Queue System ---\n";
        cout << "1. Add Customer Call\n";
        cout << "2. Serve Customer Call\n";
        cout << "3. Display Waiting Calls\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch(choice) {
            case 1:
                cout << "Enter customer name: ";
                getline(cin, name);
                callQueue.enqueue(name);
                break;
            case 2:
                callQueue.dequeue();
                break;
            case 3:
                callQueue.display();
                break;
            case 4:
                cout << "Exiting system...\n";
                break;
            default:
                cout << "Invalid choice! Try again.\n";
        }
    } while(choice != 4);

    return 0;
}

