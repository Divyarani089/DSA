#include <iostream>
using namespace std;

int passNo = 1;

// ---------------- QUICK SORT FUNCTIONS ----------------
int partitionArray(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;

    return i + 1;
}

void quickSort(int arr[], int low, int high, int n) {
    if (low < high) {
        int pi = partitionArray(arr, low, high);

        // Display array after each pass
        cout << "Pass " << passNo++ << ": ";
        for (int i = 0; i < n; i++)
            cout << arr[i] << " ";
        cout << endl;

        quickSort(arr, low, pi - 1, n);
        quickSort(arr, pi + 1, high, n);
    }
}

// ---------------- DIVIDE & CONQUER MIN/MAX ----------------
pair<int, int> findMinMax(int arr[], int low, int high) {

    // If only one element
    if (low == high)
        return make_pair(arr[low], arr[low]);

    // If two elements
    if (high == low + 1) {
        if (arr[low] < arr[high])
            return make_pair(arr[low], arr[high]);
        else
            return make_pair(arr[high], arr[low]);
    }

    int mid = (low + high) / 2;

    pair<int, int> left = findMinMax(arr, low, mid);
    pair<int, int> right = findMinMax(arr, mid + 1, high);

    int finalMin = (left.first < right.first) ? left.first : right.first;
    int finalMax = (left.second > right.second) ? left.second : right.second;

    return make_pair(finalMin, finalMax);
}

// ---------------- MAIN FUNCTION ----------------
int main() {
    int n;

    cout << "Enter number of students: ";
    cin >> n;

    int arr[n];

    cout << "Enter marks of students:\n";
    for (int i = 0; i < n; i++)
        cin >> arr[i];

    cout << "\nQuick Sort Pass-by-Pass Analysis:\n";
    quickSort(arr, 0, n - 1, n);

    cout << "\nSorted Marks (Ascending): ";
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";

    cout << endl;

    pair<int, int> ans = findMinMax(arr, 0, n - 1);

    cout << "\nMinimum Marks = " << ans.first << endl;
    cout << "Maximum Marks = " << ans.second << endl;

    return 0;
}

