#include <iostream>
#include <string>
using namespace std;

// Structure for a student node
struct Student {
    string name;
    int marks;
    int rollNo;
    Student* left;
    Student* right;
};

// Function to create a new student node
Student* createStudent(string name, int marks) {
    Student* newStudent = new Student;
    newStudent->name = name;
    newStudent->marks = marks;
    newStudent->rollNo = 0; // will assign later
    newStudent->left = newStudent->right = NULL;
    return newStudent;
}

// Insert function for BST (higher marks go to left for descending order)
Student* insert(Student* root, string name, int marks) {
    if (root == NULL)
        return createStudent(name, marks);
    
    if (marks > root->marks) // higher marks to left
        root->left = insert(root->left, name, marks);
    else
        root->right = insert(root->right, name, marks);
    
    return root;
}

// Inorder traversal to assign roll numbers
void assignRollNo(Student* root, int &roll) {
    if (root == NULL)
        return;

    assignRollNo(root->left, roll); // visit higher marks first (left)
    root->rollNo = roll++;
    assignRollNo(root->right, roll);
}

// Function to display students with roll numbers
void displayStudents(Student* root) {
    if (root == NULL)
        return;
    displayStudents(root->left);
    cout << "Roll No: " << root->rollNo 
         << ", Name: " << root->name 
         << ", Marks: " << root->marks << endl;
    displayStudents(root->right);
}

int main() {
    Student* root = NULL;
    int n;
    cout << "Enter number of students: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        string name;
        int marks;
        cout << "Enter name of student " << i + 1 << ": ";
        cin >> ws; // to consume any leftover whitespace
        getline(cin, name);
        cout << "Enter marks of " << name << ": ";
        cin >> marks;
        root = insert(root, name, marks);
    }

    int roll = 1;
    assignRollNo(root, roll);

    cout << "\nStudents with assigned roll numbers:\n";
    displayStudents(root);

    return 0;
}

