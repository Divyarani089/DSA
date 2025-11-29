#include <iostream>
using namespace std;

struct Node {
    string name;
    Node* next;
};

// Insert at end
void insert(Node*& head, string n) {
    Node* newNode = new Node;
    newNode->name = n;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
        return;
    }
    Node* temp = head;
    while (temp->next != NULL)
        temp = temp->next;

    temp->next = newNode;
}

// Check if a name exists in a list
bool exists(Node* head, string n) {
    while (head != NULL) {
        if (head->name == n)
            return true;
        head = head->next;
    }
    return false;
}

// Intersection: Students in both A and B
void intersection(Node* A, Node* B) {
    cout << "\nStudents who like BOTH Cricket and Football:\n";
    Node* temp = A;
    bool found = false;

    while (temp != NULL) {
        if (exists(B, temp->name)) {
            cout << temp->name << endl;
            found = true;
        }
        temp = temp->next;
    }
    if (!found)
        cout << "None\n";
}

// Symmetric Difference: Only Cricket or Only Football
void symmetricDifference(Node* A, Node* B) {
    cout << "\nStudents who like ONLY one sport:\n";
    bool found = false;

    Node* temp = A;
    while (temp != NULL) {
        if (!exists(B, temp->name)) {
            cout << temp->name << endl; found = true;
        }
        temp = temp->next;
    }

    temp = B;
    while (temp != NULL) {
        if (!exists(A, temp->name)) {
            cout << temp->name << endl; found = true;
        }
        temp = temp->next;
    }

    if (!found)
        cout << "None\n";
}

// Count neither Cricket nor Football
int countNeither(Node* U, Node* A, Node* B) {
    int count = 0;
    Node* temp = U;

    while (temp != NULL) {
        if (!exists(A, temp->name) && !exists(B, temp->name))
            count++;

        temp = temp->next;
    }

    return count;
}

// Display list
void display(Node* head) {
    while (head != NULL) {
        cout << head->name << " ";
        head = head->next;
    }
    cout << endl;
}

int main() {
    Node *A = NULL, *B = NULL, *U = NULL;

    int n, choice;
    string name;

    cout << "Enter total number of students in class: ";
    cin >> n;

    cout << "\nEnter names of ALL students (Universal Set):\n";
    for (int i = 0; i < n; i++) {
        cin >> name;
        insert(U, name);
    }

    int c1, c2;
    cout << "\nHow many students like Cricket? ";
    cin >> c1;

    cout << "Enter names:\n";
    for (int i = 0; i < c1; i++) {
        cin >> name;
        insert(A, name);
    }

    cout << "\nHow many students like Football? ";
    cin >> c2;

    cout << "Enter names:\n";
    for (int i = 0; i < c2; i++) {
        cin >> name;
        insert(B, name);
    }

    cout << "\nSet A (Cricket): ";
    display(A);

    cout << "Set B (Football): ";
    display(B);

    intersection(A, B);
    symmetricDifference(A, B);

    int none = countNeither(U, A, B);
    cout << "\nNumber of students who like NEITHER Cricket nor Football: " << none << endl;

    return 0;
}

