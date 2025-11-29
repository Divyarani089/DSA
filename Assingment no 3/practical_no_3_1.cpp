#include <iostream>
using namespace std;

struct Node {
    int prn;
    string name;
    Node* next;
};

class SLL {
public:
    Node* head;

    SLL() {
        head = NULL;
    }

    // ---- Add President ----
    void addPresident(int prn, string name) {
        Node* p = new Node{prn, name, head};
        head = p;
    }

    // ---- Add Secretary ----
    void addSecretary(int prn, string name) {
        Node* p = new Node{prn, name, NULL};

        if (!head) {
            head = p;
            return;
        }

        Node* temp = head;
        while (temp->next != NULL)
            temp = temp->next;

        temp->next = p;
    }

    // ---- Add Member (Middle) ----
    void addMember(int prn, string name) {
        Node* p = new Node{prn, name, NULL};

        if (!head) {
            head = p;
            return;
        }

        Node* temp = head;
        while (temp->next->next != NULL)
            temp = temp->next;

        p->next = temp->next;
        temp->next = p;
    }

    // ---- Delete President ----
    void deletePresident() {
        if (!head) return;

        Node* temp = head;
        head = head->next;
        delete temp;
    }

    // ---- Delete Secretary ----
    void deleteSecretary() {
        if (!head) return;

        if (head->next == NULL) {
            delete head;
            head = NULL;
            return;
        }

        Node* temp = head;
        while (temp->next->next != NULL)
            temp = temp->next;

        delete temp->next;
        temp->next = NULL;
    }

    // ---- Delete Member by PRN ----
    void deleteByPRN(int prn) {
        if (!head) return;

        if (head->prn == prn) {
            deletePresident();
            return;
        }

        Node* temp = head;
        while (temp->next != NULL && temp->next->prn != prn)
            temp = temp->next;

        if (temp->next) {
            Node* del = temp->next;
            temp->next = del->next;
            delete del;
        }
    }

    // ---- Count Members ----
    int count() {
        int cnt = 0;
        Node* temp = head;

        while (temp != NULL) {
            cnt++;
            temp = temp->next;
        }
        return cnt;
    }

    // ---- Display Members ----
    void display() {
        if (!head) {
            cout << "List is empty.\n";
            return;
        }

        Node* temp = head;
        cout << "PRN\tName\n----------------------\n";

        while (temp != NULL) {
            cout << temp->prn << "\t" << temp->name << endl;
            temp = temp->next;
        }
    }

    // ---- Search by PRN ----
    bool search(int prn) {
        Node* temp = head;
        while (temp != NULL) {
            if (temp->prn == prn) {
                cout << "Member Found: " << temp->name << endl;
                return true;
            }
            temp = temp->next;
        }
        cout << "Member Not Found.\n";
        return false;
    }

    // ---- Reverse Linked List ----
    void reverse() {
        Node *prev = NULL, *curr = head, *next = NULL;

        while (curr != NULL) {
            next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = next;
        }
        head = prev;
    }

    // ---- Sort by PRN ----
    void sortByPRN() {
        if (!head) return;

        for (Node* i = head; i->next != NULL; i = i->next) {
            for (Node* j = i->next; j != NULL; j = j->next) {
                if (i->prn > j->prn) {
                    swap(i->prn, j->prn);
                    swap(i->name, j->name);
                }
            }
        }
    }

    // ---- Concatenate Lists ----
    void concatenate(SLL &other) {
        if (!head) {
            head = other.head;
            return;
        }

        Node* temp = head;
        while (temp->next != NULL)
            temp = temp->next;

        temp->next = other.head;
    }
};

int main() {
    SLL divA, divB;

    int choice, prn;
    string name;

    do {
        cout << "\n--- Vertex Club Menu ---\n";
        cout << "1. Add President\n2. Add Secretary\n3. Add Member\n4. Delete President\n5. Delete Secretary\n6. Delete by PRN\n7. Count Members\n8. Display Members\n9. Search by PRN\n10. Reverse List\n11. Sort by PRN\n12. Concatenate Divisions\n13. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter PRN & Name: ";
            cin >> prn >> name;
            divA.addPresident(prn, name);
            break;

        case 2:
            cout << "Enter PRN & Name: ";
            cin >> prn >> name;
            divA.addSecretary(prn, name);
            break;

        case 3:
            cout << "Enter PRN & Name: ";
            cin >> prn >> name;
            divA.addMember(prn, name);
            break;

        case 4:
            divA.deletePresident();
            break;

        case 5:
            divA.deleteSecretary();
            break;

        case 6:
            cout << "Enter PRN to delete: ";
            cin >> prn;
            divA.deleteByPRN(prn);
            break;

        case 7:
            cout << "Total Members: " << divA.count() << endl;
            break;

        case 8:
            divA.display();
            break;

        case 9:
            cout << "Enter PRN to search: ";
            cin >> prn;
            divA.search(prn);
            break;

        case 10:
            divA.reverse();
            cout << "List Reversed.\n";
            break;

        case 11:
            divA.sortByPRN();
            cout << "List Sorted.\n";
            break;

        case 12:
            cout << "Concatenating Div A & Div B...\n";
            divA.concatenate(divB);
            break;

        case 13:
            cout << "Exiting...\n";
            break;
        }
    } while (choice != 13);

    return 0;
}

