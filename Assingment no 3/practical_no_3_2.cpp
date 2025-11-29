#include <iostream>
using namespace std;

struct Seat {
    int seatNo;
    bool booked;         // 0 ? available, 1 ? booked
    Seat *next, *prev;
};

// Create doubly circular linked list for a row
Seat* createRow() {
    Seat* head = NULL;
    Seat* temp = NULL;

    for (int i = 1; i <= 8; i++) {
        Seat* newSeat = new Seat();
        newSeat->seatNo = i;
        newSeat->booked = false;
        newSeat->next = newSeat->prev = NULL;

        if (head == NULL) {
            head = newSeat;
            temp = newSeat;
        } else {
            temp->next = newSeat;
            newSeat->prev = temp;
            temp = newSeat;
        }
    }

    // Making it circular
    temp->next = head;
    head->prev = temp;

    return head;
}

// Display seats
void display(Seat* head, int row) {
    cout << "Row " << row + 1 << ": ";
    Seat* temp = head;

    do {
        if (!temp->booked)
            cout << "[ " << temp->seatNo << " ] ";
        else
            cout << "[XX] ";
        temp = temp->next;
    } while (temp != head);

    cout << endl;
}

// Book a seat
void bookSeat(Seat* head, int seatNo) {
    Seat* temp = head;
    do {
        if (temp->seatNo == seatNo) {
            if (!temp->booked) {
                temp->booked = true;
                cout << "Seat " << seatNo << " booked successfully!\n";
            } else {
                cout << "Seat already BOOKED!\n";
            }
            return;
        }
        temp = temp->next;
    } while (temp != head);

    cout << "Invalid Seat!\n";
}

// Cancel a seat
void cancelSeat(Seat* head, int seatNo) {
    Seat* temp = head;
    do {
        if (temp->seatNo == seatNo) {
            if (temp->booked) {
                temp->booked = false;
                cout << "Booking CANCELLED for seat " << seatNo << "!\n";
            } else {
                cout << "Seat is not booked.\n";
            }
            return;
        }
        temp = temp->next;
    } while (temp != head);

    cout << "Invalid Seat!\n";
}

int main() {
    Seat* rows[8];

    // Create 8 rows
    for (int i = 0; i < 8; i++)
        rows[i] = createRow();

    int choice, row, seat;

    do {
        cout << "\n========= Galaxy Multiplex Booking System =========\n";
        cout << "1. Display Available Seats\n";
        cout << "2. Book Seats\n";
        cout << "3. Cancel Booking\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                for (int i = 0; i < 8; i++)
                    display(rows[i], i);
                break;

            case 2:
                cout << "Enter Row (1–8): ";
                cin >> row;
                cout << "Enter Seat Number (1–8): ";
                cin >> seat;
                bookSeat(rows[row - 1], seat);
                break;

            case 3:
                cout << "Enter Row (1–8): ";
                cin >> row;
                cout << "Enter Seat Number (1–8): ";
                cin >> seat;
                cancelSeat(rows[row - 1], seat);
                break;

            case 4:
                cout << "Exiting..." << endl;
                break;

            default:
                cout << "Invalid choice." << endl;
        }

    } while (choice != 4);

    return 0;
}

