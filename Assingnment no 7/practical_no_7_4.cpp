#include <iostream>
#include <stack>
using namespace std;

// Structure of a Binary Tree Node
struct Node {
    int data;
    Node* left;
    Node* right;
};

// Function to create a new node
Node* createNode(int value) {
    Node* newNode = new Node();
    newNode->data = value;
    newNode->left = newNode->right = NULL;
    return newNode;
}

// Insert node into Binary Tree (for simplicity, using BST insert)
Node* insertNode(Node* root, int value) {
    if (root == NULL) return createNode(value);

    if (value < root->data)
        root->left = insertNode(root->left, value);
    else
        root->right = insertNode(root->right, value);

    return root;
}

// Non-recursive Inorder Traversal
void inorderNonRecursive(Node* root) {
    if (root == NULL) return;

    stack<Node*> s;
    Node* current = root;

    while (current != NULL || !s.empty()) {
        while (current != NULL) {
            s.push(current);
            current = current->left;
        }
        current = s.top();
        s.pop();
        cout << current->data << " ";
        current = current->right;
    }
    cout << endl;
}

// Non-recursive Preorder Traversal
void preorderNonRecursive(Node* root) {
    if (root == NULL) return;

    stack<Node*> s;
    s.push(root);

    while (!s.empty()) {
        Node* current = s.top();
        s.pop();
        cout << current->data << " ";

        if (current->right != NULL) s.push(current->right);
        if (current->left != NULL) s.push(current->left);
    }
    cout << endl;
}

// Count number of leaf nodes
int countLeafNodes(Node* root) {
    if (root == NULL) return 0;

    stack<Node*> s;
    s.push(root);
    int leafCount = 0;

    while (!s.empty()) {
        Node* current = s.top();
        s.pop();

        if (current->left == NULL && current->right == NULL)
            leafCount++;

        if (current->right != NULL) s.push(current->right);
        if (current->left != NULL) s.push(current->left);
    }
    return leafCount;
}

// Mirror Image of Binary Tree (recursive)
void mirrorTree(Node* root) {
    if (root == NULL) return;

    // Swap left and right
    Node* temp = root->left;
    root->left = root->right;
    root->right = temp;

    mirrorTree(root->left);
    mirrorTree(root->right);
}

int main() {
    Node* root = NULL;
    int choice, value;

    do {
        cout << "\n--- Binary Tree Operations ---\n";
        cout << "1. Insert Node\n";
        cout << "2. Inorder Traversal (Non-recursive)\n";
        cout << "3. Preorder Traversal (Non-recursive)\n";
        cout << "4. Count Leaf Nodes\n";
        cout << "5. Mirror Tree\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                cout << "Enter value to insert: ";
                cin >> value;
                root = insertNode(root, value);
                break;

            case 2:
                cout << "Inorder Traversal: ";
                inorderNonRecursive(root);
                break;

            case 3:
                cout << "Preorder Traversal: ";
                preorderNonRecursive(root);
                break;

            case 4:
                cout << "Number of Leaf Nodes: " << countLeafNodes(root) << endl;
                break;

            case 5:
                mirrorTree(root);
                cout << "Tree has been mirrored.\n";
                break;

            case 6:
                cout << "Exiting program...\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }
    } while(choice != 6);

    return 0;
}

