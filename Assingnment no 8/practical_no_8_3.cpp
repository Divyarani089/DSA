#include <iostream>
#include <string>
using namespace std;

// Structure for Employee
struct Employee {
    int empId;
    string name;
    string department;
    double salary;
    Employee* left;
    Employee* right;
};

// Function to create a new employee node
Employee* createEmployee(int id, string name, string dept, double sal) {
    Employee* newEmp = new Employee;
    newEmp->empId = id;
    newEmp->name = name;
    newEmp->department = dept;
    newEmp->salary = sal;
    newEmp->left = newEmp->right = NULL;
    return newEmp;
}

// Insert employee into BST based on empId
Employee* insert(Employee* root, int id, string name, string dept, double sal) {
    if (root == NULL)
        return createEmployee(id, name, dept, sal);

    if (id < root->empId)
        root->left = insert(root->left, id, name, dept, sal);
    else if (id > root->empId)
        root->right = insert(root->right, id, name, dept, sal);
    else
        cout << "Employee with ID " << id << " already exists!\n";

    return root;
}

// Search for an employee by empId
Employee* search(Employee* root, int id) {
    if (root == NULL || root->empId == id)
        return root;
    
    if (id < root->empId)
        return search(root->left, id);
    else
        return search(root->right, id);
}

// Inorder traversal to display employees in ascending order of empId
void inorder(Employee* root) {
    if (root == NULL)
        return;

    inorder(root->left);
    cout << "EmpID: " << root->empId
         << ", Name: " << root->name
         << ", Dept: " << root->department
         << ", Salary: " << root->salary << endl;
    inorder(root->right);
}

int main() {
    Employee* root = NULL;
    int n;
    cout << "Enter number of employees: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        int id;
        string name, dept;
        double salary;
        cout << "\nEnter details for employee " << i + 1 << ":\n";
        cout << "EmpID: ";
        cin >> id;
        cin.ignore(); // clear newline from input buffer
        cout << "Name: ";
        getline(cin, name);
        cout << "Department: ";
        getline(cin, dept);
        cout << "Salary: ";
        cin >> salary;
        root = insert(root, id, name, dept, salary);
    }

    cout << "\nEmployees sorted by EmpID:\n";
    inorder(root);

    int searchId;
    cout << "\nEnter EmpID to search: ";
    cin >> searchId;
    Employee* emp = search(root, searchId);
    if (emp != NULL) {
        cout << "\nEmployee Found:\n";
        cout << "EmpID: " << emp->empId
             << ", Name: " << emp->name
             << ", Dept: " << emp->department
             << ", Salary: " << emp->salary << endl;
    } else {
        cout << "Employee with ID " << searchId << " not found.\n";
    }

    return 0;
}

