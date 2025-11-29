#include <iostream>
using namespace std;

struct Node {
    int start, end;       // Appointment time (24-hour format)
    Node* next;
};

// Create a new node
Node* createNode(int s, int e) {
    Node* temp = new Node;
    temp->start = s;
    temp->end = e;
    temp->next = NULL;
    return temp;
}

// Insert at end
void insertEnd(Node*& head, int s, int e) {
    Node* newNode = createNode(s, e);
    if (head == NULL) {
        head = newNode;
        return;
    }
    Node* temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newNode;
}

// Display all appointments
void displayList(Node* head) {
    if (head == NULL) {
        cout << "No appointments scheduled.\n";
        return;
    }

    Node* temp = head;
    cout << "\nScheduled Appointments:\n";
    while (temp != NULL) {
        cout << "• " << temp->start << ":00 - " << temp->end << ":00\n";
        temp = temp->next;
    }
}

// Check if a slot is free
bool isAvailable(Node* head, int s, int e) {
    Node* temp = head;
    while (temp != NULL) {
        if (!(e <= temp->start || s >= temp->end))
            return false; // overlapping
        temp = temp->next;
    }
    return true;
}

// Book an appointment
void bookAppointment(Node*& head, int s, int e) {
    if (!isAvailable(head, s, e)) {
        cout << "? Appointment NOT available. Overlapping slot.\n";
        return;
    }
    insertEnd(head, s, e);
    cout << "? Appointment booked successfully!\n";
}

// Cancel appointment
void cancelAppointment(Node*& head, int s, int e) {
    if (head == NULL) {
        cout << "No appointments to cancel.\n";
        return;
    }

    Node* temp = head;
    Node* prev = NULL;

    while (temp != NULL) {
        if (temp->start == s && temp->end == e) {
            if (prev == NULL)   // deleting first node
                head = temp->next;
            else
                prev->next = temp->next;

            delete temp;
            cout << "? Appointment canceled successfully!\n";
            return;
        }
        prev = temp;
        temp = temp->next;
    }

    cout << "? Appointment not found.\n";
}

// Sort by appointment time (swap DATA)
void sortByValue(Node* head) {
    if (!head) return;

    for (Node* i = head; i != NULL; i = i->next) {
        for (Node* j = i->next; j != NULL; j = j->next) {
            if (j->start < i->start) {
                // Swap data only
                swap(i->start, j->start);
                swap(i->end, j->end);
            }
        }
    }

    cout << "? Sorted by swapping DATA values.\n";
}

// Sort using POINTER MANIPULATION only
Node* sortByPointer(Node* head) {
    if (!head || !head->next) return head;

    Node* sorted = NULL; // new sorted list

    while (head != NULL) {
        Node* curr = head;
        head = head->next;

        if (sorted == NULL || curr->start < sorted->start) {
            curr->next = sorted;
            sorted = curr;
        }
        else {
            Node* temp = sorted;
            while (temp->next != NULL && temp->next->start < curr->start)
                temp = temp->next;

            curr->next = temp->next;
            temp->next = curr;
        }
    }

    cout << "? Sorted using POINTER manipulation.\n";
    return sorted;
}

int main() {
    Node* head = NULL;

    int choice;
    do {
        cout << "\n================ Appointment Scheduler ================\n";
        cout << "1. Display Appointments\n";
        cout << "2. Book Appointment\n";
        cout << "3. Cancel Appointment\n";
        cout << "4. Sort by Value (Swap Data)\n";
        cout << "5. Sort by Pointer Manipulation\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        int s, e;

        switch (choice) {
            case 1:
                displayList(head);
                break;

            case 2:
                cout << "Enter Start Time: ";
                cin >> s;
                cout << "Enter End Time: ";
                cin >> e;
                bookAppointment(head, s, e);
                break;

            case 3:
                cout << "Enter Start Time of Appointment to Cancel: ";
                cin >> s;
                cout << "Enter End Time: ";
                cin >> e;
                cancelAppointment(head, s, e);
                break;

            case 4:
                sortByValue(head);
                break;

            case 5:
                head = sortByPointer(head);
                break;

            case 6:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}

