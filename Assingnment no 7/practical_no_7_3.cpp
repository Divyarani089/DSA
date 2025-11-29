#include <iostream>
using namespace std;

// Structure of BST Node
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

// Function to insert a node in BST
Node* insertNode(Node* root, int value) {
    if (root == NULL) return createNode(value);

    if (value < root->data)
        root->left = insertNode(root->left, value);
    else if (value > root->data)
        root->right = insertNode(root->right, value);
    else
        cout << "Duplicate values not allowed in BST.\n";

    return root;
}

// Function to find minimum value in BST
int findMin(Node* root) {
    if (root == NULL) {
        cout << "BST is empty.\n";
        return -1; // Sentinel value
    }
    Node* current = root;
    while (current->left != NULL)
        current = current->left;
    return current->data;
}

// Function to find maximum value in BST
int findMax(Node* root) {
    if (root == NULL) {
        cout << "BST is empty.\n";
        return -1; // Sentinel value
    }
    Node* current = root;
    while (current->right != NULL)
        current = current->right;
    return current->data;
}

// Inorder traversal (for verification)
void inorder(Node* root) {
    if (root == NULL) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

int main() {
    Node* root = NULL;
    int choice, value;

    do {
        cout << "\n--- BST Operations ---\n";
        cout << "1. Insert Node\n";
        cout << "2. Find Minimum\n";
        cout << "3. Find Maximum\n";
        cout << "4. Display BST (Inorder)\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch(choice) {
            case 1:
                cout << "Enter value to insert: ";
                cin >> value;
                root = insertNode(root, value);
                break;

            case 2:
                cout << "Minimum value in BST: " << findMin(root) << endl;
                break;

            case 3:
                cout << "Maximum value in BST: " << findMax(root) << endl;
                break;

            case 4:
                cout << "BST Inorder: ";
                inorder(root);
                cout << endl;
                break;

            case 5:
                cout << "Exiting program...\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }
    } while(choice != 5);

    return 0;
}

