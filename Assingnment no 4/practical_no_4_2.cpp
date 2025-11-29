#include <iostream>
using namespace std;

// Structure for polynomial node
struct Node {
    int coeff;   // coefficient
    int exp;     // exponent
    Node* next;
    
    Node(int c, int e) {
        coeff = c;
        exp = e;
        next = NULL;
    }
};

// Insert term in decreasing order of exponent
void insertTerm(Node*& head, int coeff, int exp) {
    Node* newNode = new Node(coeff, exp);

    // If list is empty OR exponent is larger than head
    if (head == NULL || exp > head->exp) {
        newNode->next = head;
        head = newNode;
        return;
    }

    Node* temp = head;

    while (temp->next != NULL && temp->next->exp >= exp) {
        temp = temp->next;
    }

    newNode->next = temp->next;
    temp->next = newNode;
}

// Display polynomial
void display(Node* head) {
    if (!head) {
        cout << "0";
        return;
    }

    Node* temp = head;
    while (temp != NULL) {
        cout << temp->coeff << "x^" << temp->exp;
        if (temp->next != NULL)
            cout << " + ";
        temp = temp->next;
    }
    cout << endl;
}

// Add two polynomials
Node* addPolynomials(Node* p1, Node* p2) {
    Node* result = NULL;

    while (p1 != NULL && p2 != NULL) {
        if (p1->exp == p2->exp) {
            insertTerm(result, p1->coeff + p2->coeff, p1->exp);
            p1 = p1->next;
            p2 = p2->next;
        }
        else if (p1->exp > p2->exp) {
            insertTerm(result, p1->coeff, p1->exp);
            p1 = p1->next;
        }
        else {
            insertTerm(result, p2->coeff, p2->exp);
            p2 = p2->next;
        }
    }

    // Add remaining terms
    while (p1 != NULL) {
        insertTerm(result, p1->coeff, p1->exp);
        p1 = p1->next;
    }

    while (p2 != NULL) {
        insertTerm(result, p2->coeff, p2->exp);
        p2 = p2->next;
    }

    return result;
}

// Driver Code
int main() {
    Node* poly1 = NULL;
    Node* poly2 = NULL;

    int n1, n2, coeff, exp;

    cout << "Enter number of terms for Polynomial 1: ";
    cin >> n1;
    cout << "Enter coeff and exp for each term:\n";
    for (int i = 0; i < n1; i++) {
        cin >> coeff >> exp;
        insertTerm(poly1, coeff, exp);
    }

    cout << "Enter number of terms for Polynomial 2: ";
    cin >> n2;
    cout << "Enter coeff and exp for each term:\n";
    for (int i = 0; i < n2; i++) {
        cin >> coeff >> exp;
        insertTerm(poly2, coeff, exp);
    }

    cout << "\nPolynomial 1: ";
    display(poly1);

    cout << "Polynomial 2: ";
    display(poly2);

    Node* result = addPolynomials(poly1, poly2);

    cout << "\nResultant Polynomial (Addition): ";
    display(result);

    return 0;
}

