#include <iostream>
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

// Recursive Inorder Traversal
void inorderRecursive(Node* root) {
    if (root == NULL) return;
    inorderRecursive(root->left);
    cout << root->data << " ";
    inorderRecursive(root->right);
}

// Recursive Preorder Traversal
void preorderRecursive(Node* root) {
    if (root == NULL) return;
    cout << root->data << " ";
    preorderRecursive(root->left);
    preorderRecursive(root->right);
}

// Recursive function to count leaf nodes
int countLeafNodesRecursive(Node* root) {
    if (root == NULL) return 0;
    if (root->left == NULL && root->right == NULL) return 1;
    return countLeafNodesRecursive(root->left) + countLeafNodesRecursive(root->right);
}

// Recursive function to create mirror image of tree
void mirrorTreeRecursive(Node* root) {
    if (root == NULL) return;

    // Swap left and right children
    Node* temp = root->left;
    root->left = root->right;
    root->right = temp;

    // Recur for left and right subtrees
    mirrorTreeRecursive(root->left);
    mirrorTreeRecursive(root->right);
}

int main() {
    Node* root = NULL;
    int choice, value;

    do {
        cout << "\n--- Binary Tree Operations (Recursive) ---\n";
        cout << "1. Insert Node\n";
        cout << "2. Inorder Traversal\n";
        cout << "3. Preorder Traversal\n";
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
                inorderRecursive(root);
                cout << endl;
                break;

            case 3:
                cout << "Preorder Traversal: ";
                preorderRecursive(root);
                cout << endl;
                break;

            case 4:
                cout << "Number of Leaf Nodes: " << countLeafNodesRecursive(root) << endl;
                break;

            case 5:
                mirrorTreeRecursive(root);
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

