#include <iostream>
#include <string>
using namespace std;

// Node Structure for Generalized Linked List (GLL)
struct GNode {
    bool isAtomic;       // true = atomic data, false = sublist
    string data;         // store atomic element
    GNode* sublist;      // pointer to sublist if not atomic
    GNode* next;         // next element in the same level

    GNode(bool flag, string d = "") {
        isAtomic = flag;
        data = d;
        sublist = nullptr;
        next = nullptr;
    }
};

// Function to print the generalized list in correct format
void printGLL(GNode* head) {
    cout << "{";

    GNode* temp = head;
    while (temp != nullptr) {
        if (temp->isAtomic) {
            cout << temp->data;
        } else {
            printGLL(temp->sublist);
        }

        if (temp->next != nullptr)
            cout << ", ";
        temp = temp->next;
    }
    cout << "}";
}

int main() {
    // Manually building the example GLL structure

    // Level 1: p, q, {...}
    GNode* p = new GNode(true, "p");
    GNode* q = new GNode(true, "q");
    GNode* mainSet = new GNode(false);  // sublist
    
    p->next = q;
    q->next = mainSet;

    // Level 2 inside mainSet: r, s, t, {}, {u,v}, w, x, {y,z}, a1, b1
    GNode* r = new GNode(true, "r");
    GNode* s = new GNode(true, "s");
    GNode* t = new GNode(true, "t");
    GNode* emptySet = new GNode(false);    // empty {}

    // {u,v}
    GNode* u = new GNode(true, "u");
    GNode* v = new GNode(true, "v");
    u->next = v;
    GNode* uvSet = new GNode(false);
    uvSet->sublist = u;

    // {y,z}
    GNode* y = new GNode(true, "y");
    GNode* z = new GNode(true, "z");
    y->next = z;
    GNode* yzSet = new GNode(false);
    yzSet->sublist = y;

    GNode* w = new GNode(true, "w");
    GNode* x = new GNode(true, "x");
    GNode* a1 = new GNode(true, "a1");
    GNode* b1 = new GNode(true, "b1");

    // Linking level 2
    r->next = s;
    s->next = t;
    t->next = emptySet;
    emptySet->next = uvSet;
    uvSet->next = w;
    w->next = x;
    x->next = yzSet;
    yzSet->next = a1;
    a1->next = b1;

    mainSet->sublist = r;

    // Output
    cout << "Generalized Set Representation:\n";
    printGLL(p);
    cout << endl;

    return 0;
}

