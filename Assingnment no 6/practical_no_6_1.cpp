#include <iostream>
#include <queue>
#include <string>

using namespace std;

// Structure to store patient information
struct Patient {
    string name;
    int age;
    string problem;
};

int main() {
    queue<Patient> clinicQueue; // Queue to store patients
    int choice;

    do {
        cout << "\n--- Medical Clinic Patient Tracker ---\n";
        cout << "1. Add Patient\n";
        cout << "2. Assign Patient to Doctor\n";
        cout << "3. Display Waiting Patients\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(); // Ignore leftover newline

        switch(choice) {
            case 1: {
                Patient p;
                cout << "Enter patient name: ";
                getline(cin, p.name);
                cout << "Enter patient age: ";
                cin >> p.age;
                cin.ignore();
                cout << "Enter patient's problem: ";
                getline(cin, p.problem);
                
                clinicQueue.push(p); // Add patient to queue
                cout << "Patient added successfully!\n";
                break;
            }
            case 2: {
                if (clinicQueue.empty()) {
                    cout << "No patients in the queue.\n";
                } else {
                    Patient p = clinicQueue.front(); // Get the first patient
                    clinicQueue.pop(); // Remove from queue
                    cout << "Assigning patient to doctor...\n";
                    cout << "Patient Name: " << p.name << "\n";
                    cout << "Age: " << p.age << "\n";
                    cout << "Problem: " << p.problem << "\n";
                }
                break;
            }
            case 3: {
                if (clinicQueue.empty()) {
                    cout << "No patients waiting.\n";
                } else {
                    cout << "Patients waiting:\n";
                    queue<Patient> tempQueue = clinicQueue; // Copy to display
                    while(!tempQueue.empty()) {
                        Patient p = tempQueue.front();
                        tempQueue.pop();
                        cout << "Name: " << p.name << ", Age: " << p.age << ", Problem: " << p.problem << "\n";
                    }
                }
                break;
            }
            case 4: {
                cout << "Exiting program...\n";
                break;
            }
            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while(choice != 4);

    return 0;
}

