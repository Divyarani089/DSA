#include <iostream>
using namespace std;

#define MAX 100

// Function to convert normal matrix to sparse (3-tuple)
void convertToSparse(int mat[20][20], int r, int c, int sparse[MAX][3]) {
    int k = 1; // index for sparse matrix

    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            if (mat[i][j] != 0) {
                sparse[k][0] = i;
                sparse[k][1] = j;
                sparse[k][2] = mat[i][j];
                k++;
            }
        }
    }

    sparse[0][0] = r;
    sparse[0][1] = c;
    sparse[0][2] = k - 1;   // non-zero count
}

// Function to display sparse matrix
void displaySparse(int sparse[MAX][3]) {
    int n = sparse[0][2];
    cout << "Row\tCol\tVal\n";
    for (int i = 0; i <= n; i++) {
        cout << sparse[i][0] << "\t" << sparse[i][1] << "\t" << sparse[i][2] << endl;
    }
}

// Simple transpose of sparse matrix
void simpleTranspose(int sparse[MAX][3], int trans[MAX][3]) {
    int rows = sparse[0][0];
    int cols = sparse[0][1];
    int n = sparse[0][2];

    // dimensions swapped
    trans[0][0] = cols;
    trans[0][1] = rows;
    trans[0][2] = n;

    int k = 1;
    for (int col = 0; col < cols; col++) {
        for (int i = 1; i <= n; i++) {
            if (sparse[i][1] == col) {  // match column
                trans[k][0] = sparse[i][1]; // new row
                trans[k][1] = sparse[i][0]; // new col
                trans[k][2] = sparse[i][2];
                k++;
            }
        }
    }
}

int main() {
    int r, c;
    int mat[20][20];
    int sparse[MAX][3], trans[MAX][3];

    cout << "Enter number of rows and columns: ";
    cin >> r >> c;

    cout << "Enter matrix elements:\n";
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            cin >> mat[i][j];

    // Convert to sparse
    convertToSparse(mat, r, c, sparse);

    cout << "\nSparse Matrix (3-Tuple Representation):\n";
    displaySparse(sparse);

    // Transpose
    simpleTranspose(sparse, trans);

    cout << "\nSimple Transpose (Sparse Format):\n";
    displaySparse(trans);

    return 0;
}

