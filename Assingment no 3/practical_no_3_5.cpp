#include <iostream>
#include <string>
using namespace std;

struct Node {
    int data;
    Node* prev;
    Node* next;

    Node(int x) {
        data = x;
        prev = next = NULL;
    }
};

class BinaryDLL {
public:
    Node* head;
    Node* tail;

    BinaryDLL() {
        head = tail = NULL;
    }

    // Insert bit at end
    void insertBit(int bit) {
        Node* newNode = new Node(bit);

        if (head == NULL) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
    }

    // Insert a bit at front (used in 2's complement & addition)
    void insertAtFront(int bit) {
        Node* newNode = new Node(bit);

        if (head == NULL) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
    }

    // Display DLL bits
    void display() {
        Node* temp = head;
        while (temp != NULL) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    // 1's Complement
    BinaryDLL onesComplement() {
        BinaryDLL comp;

        Node* temp = head;
        while (temp != NULL) {
            if (temp->data == 0)
                comp.insertBit(1);
            else
                comp.insertBit(0);

            temp = temp->next;
        }
        return comp;
    }

    // 2's Complement = 1's complement + 1 (LSB side)
    BinaryDLL twosComplement() {
        BinaryDLL ones = onesComplement();

        Node* temp = ones.tail;
        int carry = 1;

        while (temp != NULL && carry == 1) {
            int sum = temp->data + carry;
            temp->data = sum % 2;
            carry = sum / 2;
            temp = temp->prev;
        }

        if (carry == 1) {
            ones.insertAtFront(1);
        }

        return ones;
    }

    // Add two binary DLL numbers
    static BinaryDLL add(BinaryDLL &a, BinaryDLL &b) {
        BinaryDLL result;

        Node* p = a.tail;
        Node* q = b.tail;

        int carry = 0;

        while (p != NULL || q != NULL || carry != 0) {
            int x = (p != NULL ? p->data : 0);
            int y = (q != NULL ? q->data : 0);

            int sum = x + y + carry;

            result.insertAtFront(sum % 2);
            carry = sum / 2;

            if (p != NULL) p = p->prev;
            if (q != NULL) q = q->prev;
        }

        return result;
    }
};

int main() {
    BinaryDLL num1, num2;
    string s1, s2;

    cout << "Enter the first binary number: ";
    cin >> s1;

    // Insert bits manually (C++98 loop)
    for (int i = 0; i < s1.length(); i++) {
        num1.insertBit(s1[i] - '0');
    }

    cout << "\nStored Binary Number (DLL): ";
    num1.display();

    cout << "1's Complement: ";
    BinaryDLL ones = num1.onesComplement();
    ones.display();

    cout << "2's Complement: ";
    BinaryDLL twos = num1.twosComplement();
    twos.display();

    cout << "\nEnter the second binary number: ";
    cin >> s2;

    for (int i = 0; i < s2.length(); i++) {
        num2.insertBit(s2[i] - '0');
    }

    cout << "Stored Second Binary Number (DLL): ";
    num2.display();

    BinaryDLL sum = BinaryDLL::add(num1, num2);

    cout << "\nResult of Addition: ";
    sum.display();

    return 0;
}

