#include <iostream>
#include <string>
using namespace std;

// Node for Generalized Linked List
class GNode {
public:
    bool isAtomic;        // true = atomic data, false = sublist
    string data;          // stores atomic data
    GNode* next;          // pointer to next element in same level
    GNode* sublist;       // pointer to sublist

    // Constructor for atomic element
    GNode(bool atomic, string value) {
        isAtomic = atomic;
        data = value;
        next = NULL;
        sublist = NULL;
    }
};

// Function to print GLL in set format
void printGLL(GNode* head) {
    cout << "{ ";
    GNode* temp = head;

    while (temp != NULL) {
        if (temp->isAtomic) {
            cout << temp->data;
        } else {
            printGLL(temp->sublist);
        }

        if (temp->next != NULL)
            cout << ", ";

        temp = temp->next;
    }

    cout << " }";
}

// Helper: Create atomic node
GNode* atomic(string val) {
    return new GNode(true, val);
}

// Helper: Create sublist node
GNode* sub(GNode* child) {
    GNode* node = new GNode(false, "");
    node->sublist = child;
    return node;
}

int main() {
    /*
       Representing:
       S = { p, q, { r, s, t, {}, {u, v}, w, x, {y, z}, a1, b1 } }
    */

    // Inner set {u, v}
    GNode* uv = atomic("u");
    uv->next = atomic("v");

    // Inner set {y, z}
    GNode* yz = atomic("y");
    yz->next = atomic("z");

    // Middle big set { r, s, t, {}, {u,v}, w, x, {y,z}, a1, b1 }
    GNode* mid = atomic("r");
    mid->next = atomic("s");
    mid->next->next = atomic("t");

    // Empty set {}
    mid->next->next->next = sub(NULL);

    // {u,v}
    mid->next->next->next->next = sub(uv);

    // w, x
    mid->next->next->next->next->next = atomic("w");
    mid->next->next->next->next->next->next = atomic("x");

    // {y,z}
    mid->next->next->next->next->next->next->next = sub(yz);

    // a1, b1
    mid->next->next->next->next->next->next->next->next = atomic("a1");
    mid->next->next->next->next->next->next->next->next->next = atomic("b1");

    // MAIN SET S = { p, q, <big set> }
    GNode* S = atomic("p");
    S->next = atomic("q");
    S->next->next = sub(mid);

    cout << "Generalized Linked List (Set Representation):\n";
    printGLL(S);

    return 0;
}

