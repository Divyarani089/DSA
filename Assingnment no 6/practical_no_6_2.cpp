#include <iostream>
using namespace std;

#define MAX 5  // Maximum number of orders

class PizzaParlour {
    int orders[MAX];
    int front, rear;
public:
    PizzaParlour() {
        front = -1;
        rear = -1;
    }

    // Check if the queue is full
    bool isFull() {
        return (front == 0 && rear == MAX - 1) || (rear + 1) % MAX == front;
    }

    // Check if the queue is empty
    bool isEmpty() {
        return front == -1;
    }

    // Place a new order
    void placeOrder(int orderNo) {
        if (isFull()) {
            cout << "Orders are full. Cannot accept new order.\n";
            return;
        }
        if (front == -1) front = 0;
        rear = (rear + 1) % MAX;
        orders[rear] = orderNo;
        cout << "Order #" << orderNo << " placed successfully!\n";
    }

    // Serve the next order
    void serveOrder() {
        if (isEmpty()) {
            cout << "No orders to serve.\n";
            return;
        }
        cout << "Serving Order #" << orders[front] << endl;
        if (front == rear) {
            // Last order served
            front = rear = -1;
        } else {
            front = (front + 1) % MAX;
        }
    }

    // Display all waiting orders
    void displayOrders() {
        if (isEmpty()) {
            cout << "No orders in the queue.\n";
            return;
        }
        cout << "Orders waiting:\n";
        int i = front;
        while (true) {
            cout << "Order #" << orders[i] << endl;
            if (i == rear) break;
            i = (i + 1) % MAX;
        }
    }
};

int main() {
    PizzaParlour parlour;
    int choice, orderNo = 1;

    do {
        cout << "\n--- Pizza Parlour Order System ---\n";
        cout << "1. Place Order\n";
        cout << "2. Serve Order\n";
        cout << "3. Display Orders\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                parlour.placeOrder(orderNo++);
                break;
            case 2:
                parlour.serveOrder();
                break;
            case 3:
                parlour.displayOrders();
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

