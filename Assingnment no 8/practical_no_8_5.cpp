#include <iostream>
#include <string>
using namespace std;

// Structure for Product node
struct Product {
    string code;
    string name;
    double price;
    int quantity;
    string dateReceived;
    string expirationDate;
    Product* left;
    Product* right;
};

// Function to create a new product node
Product* createProduct(string code, string name, double price, int quantity, string dateReceived, string expirationDate) {
    Product* newProduct = new Product;
    newProduct->code = code;
    newProduct->name = name;
    newProduct->price = price;
    newProduct->quantity = quantity;
    newProduct->dateReceived = dateReceived;
    newProduct->expirationDate = expirationDate;
    newProduct->left = newProduct->right = NULL;
    return newProduct;
}

// Insert product into BST organized by name
Product* insert(Product* root, string code, string name, double price, int quantity, string dateReceived, string expirationDate) {
    if (root == NULL)
        return createProduct(code, name, price, quantity, dateReceived, expirationDate);

    if (name < root->name)
        root->left = insert(root->left, code, name, price, quantity, dateReceived, expirationDate);
    else if (name > root->name)
        root->right = insert(root->right, code, name, price, quantity, dateReceived, expirationDate);
    else
        cout << "Product with name '" << name << "' already exists!\n";

    return root;
}

// Find minimum node in BST (used for deletion)
Product* findMin(Product* root) {
    while (root->left != NULL)
        root = root->left;
    return root;
}

// Delete a product by its name (BST deletion)
Product* deleteByName(Product* root, string name) {
    if (root == NULL)
        return NULL;

    if (name < root->name)
        root->left = deleteByName(root->left, name);
    else if (name > root->name)
        root->right = deleteByName(root->right, name);
    else {
        // Node found
        if (root->left == NULL) {
            Product* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == NULL) {
            Product* temp = root->left;
            delete root;
            return temp;
        } else {
            Product* temp = findMin(root->right);
            root->code = temp->code;
            root->name = temp->name;
            root->price = temp->price;
            root->quantity = temp->quantity;
            root->dateReceived = temp->dateReceived;
            root->expirationDate = temp->expirationDate;
            root->right = deleteByName(root->right, temp->name);
        }
    }
    return root;
}

// Delete a product by unique product code
Product* deleteByCode(Product* root, string code) {
    if (root == NULL)
        return NULL;

    if (code < root->code)
        root->left = deleteByCode(root->left, code);
    else if (code > root->code)
        root->right = deleteByCode(root->right, code);
    else {
        // Found node with matching code
        return deleteByName(root, root->name);
    }
    root->left = deleteByCode(root->left, code);
    root->right = deleteByCode(root->right, code);
    return root;
}

// Delete all expired products based on current date
Product* deleteExpired(Product* root, string currentDate) {
    if (root == NULL)
        return NULL;

    root->left = deleteExpired(root->left, currentDate);
    root->right = deleteExpired(root->right, currentDate);

    if (root->expirationDate <= currentDate) {
        root = deleteByName(root, root->name);
    }
    return root;
}

// Inorder traversal to display all products
void inorder(Product* root) {
    if (root == NULL)
        return;

    inorder(root->left);
    cout << "Code: " << root->code
         << ", Name: " << root->name
         << ", Price: $" << root->price
         << ", Quantity: " << root->quantity
         << ", Received: " << root->dateReceived
         << ", Expiry: " << root->expirationDate << endl;
    inorder(root->right);
}

int main() {
    Product* root = NULL;
    int n;
    cout << "Enter number of products to add: ";
    cin >> n;
    cin.ignore();

    for (int i = 0; i < n; i++) {
        string code, name, dateReceived, expirationDate;
        double price;
        int quantity;

        cout << "\nEnter details for product " << i + 1 << ":\n";
        cout << "Product Code: ";
        getline(cin, code);
        cout << "Product Name: ";
        getline(cin, name);
        cout << "Price: $";
        cin >> price;
        cout << "Quantity: ";
        cin >> quantity;
        cin.ignore();
        cout << "Date Received (YYYY-MM-DD): ";
        getline(cin, dateReceived);
        cout << "Expiration Date (YYYY-MM-DD): ";
        getline(cin, expirationDate);

        root = insert(root, code, name, price, quantity, dateReceived, expirationDate);
    }

    int choice;
    string code, currentDate;
    do {
        cout << "\n--- Product Inventory Menu ---\n";
        cout << "1. Display All Products\n";
        cout << "2. Delete a Product by Code\n";
        cout << "3. Delete All Expired Products\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                cout << "\n--- Inventory ---\n";
                inorder(root);
                break;
            case 2:
                cout << "Enter Product Code to delete: ";
                getline(cin, code);
                root = deleteByCode(root, code);
                cout << "Product deleted (if existed).\n";
                break;
            case 3:
                cout << "Enter current date (YYYY-MM-DD): ";
                getline(cin, currentDate);
                root = deleteExpired(root, currentDate);
                cout << "All expired products deleted.\n";
                break;
            case 4:
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 4);

    return 0;
}

