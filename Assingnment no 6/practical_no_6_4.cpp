#include <iostream>
using namespace std;

#define MAX 5  // Maximum size for each queue

class MultiQueue {
    int queue1[MAX], queue2[MAX];
    int front1, rear1, front2, rear2;
public:
    MultiQueue() {
        front1 = rear1 = -1;
        front2 = rear2 = -1;
    }

    // Check if a queue is full
    bool isFull(int q) {
        if (q == 1) return rear1 == MAX - 1;
        else return rear2 == MAX - 1;
    }

    // Check if a queue is empty
    bool isEmpty(int q) {
        if (q == 1) return front1 == -1;
        else return front2 == -1;
    }

    // Add element to a queue
    void addQueue(int q, int value) {
        if (isFull(q)) {
            cout << "Queue " << q << " is full. Cannot add element.\n";
            return;
        }
        if (q == 1) {
            if (front1 == -1) front1 = 0;
            rear1++;
            queue1[rear1] = value;
        } else {
            if (front2 == -1) front2 = 0;
            rear2++;
            queue2[rear2] = value;
        }
        cout << "Element " << value << " added to Queue " << q << ".\n";
    }

    // Delete element from a queue
    void deleteQueue(int q) {
        if (isEmpty(q)) {
            cout << "Queue " << q << " is empty. Cannot delete element.\n";
            return;
        }
        if (q == 1) {
            cout << "Deleted element from Queue 1: " << queue1[front1] << endl;
            if (front1 == rear1) front1 = rear1 = -1; // Queue becomes empty
            else front1++;
        } else {
            cout << "Deleted element from Queue 2: " << queue2[front2] << endl;
            if (front2 == rear2) front2 = rear2 = -1; // Queue becomes empty
            else front2++;
        }
    }

    // Display elements of a queue
    void displayQueue(int q) {
        if (isEmpty(q)) {
            cout << "Queue " << q << " is empty.\n";
            return;
        }
        cout << "Queue " << q << " elements: ";
        if (q == 1) {
            for (int i = front1; i <= rear1; i++)
                cout << queue1[i] << " ";
        } else {
            for (int i = front2; i <= rear2; i++)
                cout << queue2[i] << " ";
        }
        cout << endl;
    }
};

int main() {
    MultiQueue mq;
    int choice, qNum, value;

    do {
        cout << "\n--- Multi Queue System ---\n";
        cout << "1. Add to Queue\n";
        cout << "2. Delete from Queue\n";
        cout << "3. Display Queue\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                cout << "Enter Queue number (1 or 2): ";
                cin >> qNum;
                cout << "Enter value to add: ";
                cin >> value;
                mq.addQueue(qNum, value);
                break;

            case 2:
                cout << "Enter Queue number (1 or 2): ";
                cin >> qNum;
                mq.deleteQueue(qNum);
                break;

            case 3:
                cout << "Enter Queue number (1 or 2): ";
                cin >> qNum;
                mq.displayQueue(qNum);
                break;

            case 4:
                cout << "Exiting program...\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while(choice != 4);

    return 0;
}

