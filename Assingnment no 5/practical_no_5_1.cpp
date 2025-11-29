#include <iostream>
using namespace std;

// Node structure for linked list
struct Node {
    int price;
    Node* next;
};

// Stack class using linked list
class StockStack {
private:
    Node* top;  // pointer to the top of the stack

public:
    // Constructor
    StockStack() {
        top = NULL;  // use NULL instead of nullptr
    }

    // 1. record(price): Add a new stock price
    void record(int price) {
        Node* newNode = new Node();
        newNode->price = price;
        newNode->next = top;
        top = newNode;
        cout << "Recorded price: " << price << endl;
    }

    // 2. remove(): Remove and return the most recent price
    int remove() {
        if (isEmpty()) {
            cout << "No prices to remove!" << endl;
            return -1;
        }
        int removedPrice = top->price;
        Node* temp = top;
        top = top->next;
        delete temp;
        return removedPrice;
    }

    // 3. latest(): Return the most recent price without removing it
    int latest() {
        if (isEmpty()) {
            cout << "No prices recorded!" << endl;
            return -1;
        }
        return top->price;
    }

    // 4. isEmpty(): Check if stack is empty
    bool isEmpty() {
        return top == NULL;  // use NULL instead of nullptr
    }
};

// Main function to interact with the user
int main() {
    StockStack tracker;
    int choice, price;

    do {
        cout << "\n--- Stock Price Tracker ---\n";
        cout << "1. Record new price\n";
        cout << "2. Remove latest price\n";
        cout << "3. Show latest price\n";
        cout << "4. Check if empty\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter price to record: ";
                cin >> price;
                tracker.record(price);
                break;

            case 2:
                price = tracker.remove();
                if (price != -1)
                    cout << "Removed latest price: " << price << endl;
                break;

            case 3:
                price = tracker.latest();
                if (price != -1)
                    cout << "Latest price: " << price << endl;
                break;

            case 4:
                if (tracker.isEmpty())
                    cout << "No prices recorded." << endl;
                else
                    cout << "Prices are available." << endl;
                break;

            case 5:
                cout << "Exiting program..." << endl;
                break;

            default:
                cout << "Invalid choice! Try again." << endl;
        }

    } while (choice != 5);

    return 0;
}

