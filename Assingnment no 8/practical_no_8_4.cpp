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

// Inorder traversal to display all products (sorted by name)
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

// Preorder traversal to display expired items
void listExpired(Product* root, string currentDate) {
    if (root == NULL)
        return;

    // Compare expiration date with current date
    if (root->expirationDate <= currentDate) {
        cout << "Code: " << root->code
             << ", Name: " << root->name
             << ", Price: $" << root->price
             << ", Quantity: " << root->quantity
             << ", Received: " << root->dateReceived
             << ", Expiry: " << root->expirationDate << endl;
    }

    listExpired(root->left, currentDate);
    listExpired(root->right, currentDate);
}

int main() {
    Product* root = NULL;
    int n;
    cout << "Enter number of products: ";
    cin >> n;
    cin.ignore(); // clear input buffer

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

    cout << "\n--- All Products (Sorted by Name) ---\n";
    inorder(root);

    string currentDate;
    cout << "\nEnter current date to list expired items (YYYY-MM-DD): ";
    getline(cin, currentDate);

    cout << "\n--- Expired Products (Preorder) ---\n";
    listExpired(root, currentDate);

    return 0;
}

