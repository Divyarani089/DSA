#include <iostream>
using namespace std;

#define MAX 100

// Function to display sparse matrix (triplet form)
void displaySparse(int s[][3]) {
    int n = s[0][2];
    cout << "Row\tCol\tVal\n";
    for (int i = 0; i <= n; i++)
        cout << s[i][0] << "\t" << s[i][1] << "\t" << s[i][2] << endl;
}

// Fast Transpose of Sparse Matrix
void fastTranspose(int s[][3], int t[][3]) {

    int rows = s[0][0];
    int cols = s[0][1];
    int n = s[0][2];

    t[0][0] = cols;
    t[0][1] = rows;
    t[0][2] = n;

    if (n == 0) return;

    int count[MAX] = {0};   // count of values in each column
    int index[MAX] = {0};   // starting index for each column

    // Step 1: Count occurrences of each column
    for (int i = 1; i <= n; i++)
        count[s[i][1]]++;

    // Step 2: Compute starting positions
    index[0] = 1;
    for (int i = 1; i < cols; i++)
        index[i] = index[i - 1] + count[i - 1];

    // Step 3: Fill transposed matrix
    for (int i = 1; i <= n; i++) {
        int col = s[i][1];
        int pos = index[col]++;

        t[pos][0] = s[i][1];
        t[pos][1] = s[i][0];
        t[pos][2] = s[i][2];
    }
}

int main() {

    int r, c;
    int mat[20][20];
    int sparse[MAX][3], trans[MAX][3];

    cout << "Enter rows and columns of matrix: ";
    cin >> r >> c;

    cout << "Enter matrix elements:\n";
    int k = 1; // index for sparse form
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            cin >> mat[i][j];
            if (mat[i][j] != 0) {
                sparse[k][0] = i;
                sparse[k][1] = j;
                sparse[k][2] = mat[i][j];
                k++;
            }
        }
    }

    // Header of sparse matrix
    sparse[0][0] = r;
    sparse[0][1] = c;
    sparse[0][2] = k - 1;

    cout << "\nOriginal Sparse Matrix (Triplet Form):\n";
    displaySparse(sparse);

    // Fast Transpose
    fastTranspose(sparse, trans);

    cout << "\nFast Transpose (Triplet Form):\n";
    displaySparse(trans);

    return 0;
}

