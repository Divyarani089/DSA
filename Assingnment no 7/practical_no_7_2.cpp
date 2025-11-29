#include <iostream>
#include <queue>
using namespace std;

// BST Node structure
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

// Insert a node into BST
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

// Count total nodes in BST
int countNodes(Node* root) {
    if (root == NULL) return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

// Compute height of BST
int heightBST(Node* root) {
    if (root == NULL) return 0;
    int leftHeight = heightBST(root->left);
    int rightHeight = heightBST(root->right);
    return 1 + max(leftHeight, rightHeight);
}

// Generate mirror image of BST
void mirrorBST(Node* root) {
    if (root == NULL) return;

    // Swap left and right children
    Node* temp = root->left;
    root->left = root->right;
    root->right = temp;

    // Recur for left and right subtrees
    mirrorBST(root->left);
    mirrorBST(root->right);
}

// Level-wise display (BFS)
void levelOrderDisplay(Node* root) {
    if (root == NULL) {
        cout << "BST is empty.\n";
        return;
    }

    queue<Node*> q;
    q.push(root);

    while (!q.empty()) {
        Node* temp = q.front();
        q.pop();
        cout << temp->data << " ";

        if (temp->left != NULL) q.push(temp->left);
        if (temp->right != NULL) q.push(temp->right);
    }
    cout << endl;
}

int main() {
    Node* root = NULL;
    int choice, value;

    do {
        cout << "\n--- BST Operations ---\n";
        cout << "1. Insert Node\n";
        cout << "2. Count Total Nodes\n";
        cout << "3. Compute Height\n";
        cout << "4. Mirror Image\n";
        cout << "5. Level-wise Display\n";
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
                cout << "Total nodes in BST: " << countNodes(root) << endl;
                break;

            case 3:
                cout << "Height of BST: " << heightBST(root) << endl;
                break;

            case 4:
                mirrorBST(root);
                cout << "BST has been mirrored.\n";
                break;

            case 5:
                cout << "Level-wise BST: ";
                levelOrderDisplay(root);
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

