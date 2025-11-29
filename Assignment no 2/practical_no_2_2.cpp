#include <iostream>
#include <string>
using namespace std;

struct Student {
    string student_name;
    int student_roll_no;
    int total_marks;
};

// Bubble Sort function
int bubbleSort(Student arr[], int n) {
    int swap_count = 0;
    for(int i = 0; i < n-1; i++) {
        for(int j = 0; j < n-i-1; j++) {
            if(arr[j].student_roll_no > arr[j+1].student_roll_no) {
                swap(arr[j], arr[j+1]);
                swap_count++;
            }
        }
    }
    return swap_count;
}

// Partition function for Quick Sort
int partition(Student arr[], int low, int high, int &swap_count) {
    int pivot = arr[high].student_roll_no;
    int i = low - 1;
    for(int j = low; j < high; j++) {
        if(arr[j].student_roll_no < pivot) {
            i++;
            swap(arr[i], arr[j]);
            swap_count++;
        }
    }
    swap(arr[i+1], arr[high]);
    swap_count++;
    return i+1;
}

// Quick Sort function
void quickSort(Student arr[], int low, int high, int &swap_count) {
    if(low < high) {
        int pi = partition(arr, low, high, swap_count);
        quickSort(arr, low, pi-1, swap_count);
        quickSort(arr, pi+1, high, swap_count);
    }
}

// Display function
void display(Student arr[], int n) {
    cout << "Roll No\tName\tMarks\n";
    for(int i = 0; i < n; i++) {
        cout << arr[i].student_roll_no << "\t" << arr[i].student_name << "\t" << arr[i].total_marks << "\n";
    }
    cout << endl;
}

int main() {
    Student students[] = {
        {"Alice", 32, 85},
        {"Bob", 25, 92},
        {"Charlie", 11, 78},
        {"David", 45, 88},
        {"Eve", 19, 64}
    };
    int n = sizeof(students)/sizeof(students[0]);

    // Bubble Sort
    Student bubbleArr[n];
    copy(students, students+n, bubbleArr);
    int bubbleSwaps = bubbleSort(bubbleArr, n);
    cout << "Bubble Sort Result:\n";
    display(bubbleArr, n);
    cout << "Swaps performed (Bubble): " << bubbleSwaps << "\n\n";

    // Quick Sort
    Student quickArr[n];
    copy(students, students+n, quickArr);
    int quickSwaps = 0;
    quickSort(quickArr, 0, n-1, quickSwaps);
    cout << "Quick Sort Result:\n";
    display(quickArr, n);
    cout << "Swaps performed (Quick): " << quickSwaps << "\n";

    return 0;
}

