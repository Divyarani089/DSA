#include <iostream>
#include <cstring>
using namespace std;

struct Student {
    char name[50];
    int roll;
    char year[10];   // SY, TY, BTech
    char div[10];    // X, Y, Z
};

int main() {
    int n;
    cout << "Enter number of students on ground: ";
    cin >> n;

    Student s[100];

    cout << "\nEnter details of students:\n";
    for (int i = 0; i < n; i++) {
        cout << "\nStudent " << i + 1 << ":\n";
        cout << "Name: ";
        cin >> s[i].name;
        cout << "Roll No: ";
        cin >> s[i].roll;
        cout << "Year (SY/TY/BTech): ";
        cin >> s[i].year;
        cout << "Division: ";
        cin >> s[i].div;
    }

    // Searching for SY, Div X, Name XYZ, Roll 17
    bool found = false;

    for (int i = 0; i < n; i++) {
        if (strcmp(s[i].year, "SY") == 0 &&
            strcmp(s[i].div, "X") == 0 &&
            strcmp(s[i].name, "XYZ") == 0 &&
            s[i].roll == 17) 
        {
            cout << "\nStudent Found!\n";
            cout << "Name: " << s[i].name << endl;
            cout << "Roll No: " << s[i].roll << endl;
            cout << "Year: " << s[i].year << endl;
            cout << "Division: " << s[i].div << endl;
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "\nStudent NOT Found on the ground.\n";
    }

    return 0;
}

