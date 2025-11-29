#include <iostream>
#include <queue>
#include <string>
using namespace std;

int main() {
    queue<string> passengerQueue; // Queue to store passenger names
    int choice;
    string name;

    do {
        cout << "\n--- Ticket Agent Queue System ---\n";
        cout << "1. Add Passenger\n";
        cout << "2. Display Passenger at Front\n";
        cout << "3. Serve Passenger (Remove from Queue)\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(); // To ignore leftover newline

        switch(choice) {
            case 1:
                cout << "Enter passenger name: ";
                getline(cin, name);
                passengerQueue.push(name);
                cout << "Passenger " << name << " added to the queue.\n";
                break;

            case 2:
                if (passengerQueue.empty()) {
                    cout << "No passengers in the queue.\n";
                } else {
                    cout << "Passenger at front: " << passengerQueue.front() << endl;
                }
                break;

            case 3:
                if (passengerQueue.empty()) {
                    cout << "No passengers to serve.\n";
                } else {
                    cout << "Serving passenger: " << passengerQueue.front() << endl;
                    passengerQueue.pop();
                }
                break;

            case 4:
                cout << "Exiting program...\n";
                cout << "Number of passengers left in the queue: " << passengerQueue.size() << endl;
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while(choice != 4);

    return 0;
}

