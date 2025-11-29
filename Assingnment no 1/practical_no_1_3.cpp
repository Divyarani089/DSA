#include <iostream>
#include <ctime>
using namespace std;

#define N 500   // Size of matrix (you can change)

int A[N][N], B[N][N], C[N][N];

void fillMatrices() {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            A[i][j] = 1;
            B[i][j] = 2;
            C[i][j] = 0;
        }
}

// Row-major multiplication (cache-friendly)
void rowMajorMultiply() {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            int sum = 0;
            for (int k = 0; k < N; k++)      // Access B row-wise
                sum += A[i][k] * B[k][j];
            C[i][j] = sum;
        }
}

// Column-major multiplication (cache-inefficient)
void columnMajorMultiply() {
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            int sum = 0;
            for (int k = 0; k < N; k++)      // Access B column-wise (bad for cache)
                sum += A[i][k] * B[j][k];    // Wrong order for cache
            C[i][j] = sum;
        }
}

int main() {
    fillMatrices();
    clock_t start, end;

    // Row-major
    start = clock();
    rowMajorMultiply();
    end = clock();
    double rowMajorTime = double(end - start) / CLOCKS_PER_SEC;

    // Column-major
    start = clock();
    columnMajorMultiply();
    end = clock();
    double colMajorTime = double(end - start) / CLOCKS_PER_SEC;

    cout << "Matrix Multiplication Performance\n";
    cout << "--------------------------------\n";
    cout << "Row-major order time:    " << rowMajorTime << " sec\n";
    cout << "Column-major order time: " << colMajorTime << " sec\n";

    return 0;
}

