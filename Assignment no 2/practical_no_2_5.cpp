#include <iostream>
using namespace std;

struct Employee {
    string name;
    float height, weight;
    float avg;       // average = (height + weight) / 2
};

// ----- Merge Function -----
void merge(Employee arr[], int l, int m, int r) 
{
    int n1 = m - l + 1;
    int n2 = r - m;

    Employee left[n1], right[n2];

    for (int i = 0; i < n1; i++)
        left[i] = arr[l + i];

    for (int i = 0; i < n2; i++)
        right[i] = arr[m + 1 + i];

    int i = 0, j = 0, k = l;

    while (i < n1 && j < n2) {
        if (left[i].avg <= right[j].avg)
            arr[k++] = left[i++];
        else
            arr[k++] = right[j++];
    }

    while (i < n1)
        arr[k++] = left[i++];

    while (j < n2)
        arr[k++] = right[j++];
}

// ----- Merge Sort -----
void mergeSort(Employee arr[], int l, int r) 
{
    if (l < r) {
        int mid = (l + r) / 2;
        mergeSort(arr, l, mid);
        mergeSort(arr, mid + 1, r);
        merge(arr, l, mid, r);
    }
}

// ----- Selection Sort -----
void selectionSort(Employee arr[], int n)
{
    for (int i = 0; i < n - 1; i++) 
    {
        int minIndex = i;
        for (int j = i + 1; j < n; j++)
        {
            if (arr[j].avg < arr[minIndex].avg)
                minIndex = j;
        }
        Employee temp = arr[i];
        arr[i] = arr[minIndex];
        arr[minIndex] = temp;
    }
}

// ----- Display Function -----
void display(Employee arr[], int n)
{
    for (int i = 0; i < n; i++) {
        cout << arr[i].name << "  (H=" << arr[i].height 
             << ", W=" << arr[i].weight << ", Avg=" 
             << arr[i].avg << ")\n";
    }
}

// ----- MAIN FUNCTION -----
int main()
{
    int n;
    cout << "Enter number of employees: ";
    cin >> n;

    Employee emp1[n], emp2[n];

    cout << "\nEnter Name, Height & Weight:\n";
    for (int i = 0; i < n; i++) 
    {
        cin >> emp1[i].name >> emp1[i].height >> emp1[i].weight;
        emp1[i].avg = (emp1[i].height + emp1[i].weight) / 2;
        emp2[i] = emp1[i];   // copy for selection sort
    }

    // Merge Sort
    mergeSort(emp1, 0, n - 1);

    // Selection Sort
    selectionSort(emp2, n);

    cout << "\nSorted Using Merge Sort (Ascending by Average):\n";
    display(emp1, n);

    cout << "\nSorted Using Selection Sort (Ascending by Average):\n";
    display(emp2, n);

    cout << "\nTIME COMPLEXITY ANALYSIS:\n";
    cout << "Merge Sort:      O(n log n)\n";
    cout << "Selection Sort:  O(n^2)\n";

    cout << "\nCONCLUSION:\n";
    cout << "Merge Sort takes LESS time because O(n log n) < O(n^2).\n"
            "Therefore, Merge Sort is faster than Selection Sort for larger lists.\n";

    return 0;
}

