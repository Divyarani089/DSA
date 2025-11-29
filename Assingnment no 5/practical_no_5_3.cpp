#include <iostream>
using namespace std;

#define MAX 100  // Maximum size of array

class MultiStack {
    int *arr;       // Array to store stack elements
    int *top;       // Array to store tops of each stack
    int nStacks;    // Number of stacks
    int size;       // Total size of array
public:
    MultiStack(int n, int s) {
        nStacks = n;
        size = s;
        arr = new int[size];
        top = new int[nStacks];

        // Initialize tops of all stacks as -1
        for (int i = 0; i < nStacks; i++)
            top[i] = -1;
    }

    // Push element into a specific stack
    void push(int stackNum, int value) {
        if (top[stackNum] >= (size / nStacks) - 1) {
            cout << "Stack Overflow in stack " << stackNum + 1 << endl;
            return;
        }
        top[stackNum]++;
        int index = stackNum * (size / nStacks) + top[stackNum];
        arr[index] = value;
        cout << "Pushed " << value << " into stack " << stackNum + 1 << endl;
    }

    // Pop element from a specific stack
    void pop(int stackNum) {
        if (top[stackNum] == -1) {
            cout << "Stack Underflow in stack " << stackNum + 1 << endl;
            return;
        }
        int index = stackNum * (size / nStacks) + top[stackNum];
        cout << "Popped " << arr[index] << " from stack " << stackNum + 1 << endl;
        top[stackNum]--;
    }

    // Display a specific stack
    void display(int stackNum) {
        if (top[stackNum] == -1) {
            cout << "Stack " << stackNum + 1 << " is empty.\n";
            return;
        }
        cout << "Stack " << stackNum + 1 << " elements: ";
        for (int i = 0; i <= top[stackNum]; i++) {
            int index = stackNum * (size / nStacks) + i;
            cout << arr[index] << " ";
        }
        cout << endl;
    }
};

int main() {
    int nStacks, size;
    cout << "Enter number of stacks: ";
    cin >> nStacks;
    cout << "Enter total array size: ";
    cin >> size;

    MultiStack ms(nStacks, size);

    int choice, stackNum, value;
    do {
        cout << "\n--- Multi Stack Operations ---\n";
        cout << "1. Push\n2. Pop\n3. Display\n4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter stack number (1-" << nStacks << "): ";
            cin >> stackNum;
            cout << "Enter value to push: ";
            cin >> value;
            if(stackNum >=1 && stackNum <= nStacks)
                ms.push(stackNum - 1, value);
            else
                cout << "Invalid stack number!\n";
            break;
        case 2:
            cout << "Enter stack number (1-" << nStacks << "): ";
            cin >> stackNum;
            if(stackNum >=1 && stackNum <= nStacks)
                ms.pop(stackNum - 1);
            else
                cout << "Invalid stack number!\n";
            break;
        case 3:
            for(int i = 0; i < nStacks; i++)
                ms.display(i);
            break;
        case 4:
            cout << "Exiting program...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while(choice != 4);

    return 0;
}

