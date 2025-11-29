#include <iostream>
using namespace std;

// Print Square
void printSquare(int square[50][50], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            cout << square[i][j] << "\t";
        cout << endl;
    }
}

// Verify Magic Square
bool verifyMagic(int sq[50][50], int n) {
    int magicSum = n * (n * n + 1) / 2;

    // Rows
    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = 0; j < n; j++)
            sum += sq[i][j];
        if (sum != magicSum) return false;
    }

    // Columns
    for (int j = 0; j < n; j++) {
        int sum = 0;
        for (int i = 0; i < n; i++)
            sum += sq[i][j];
        if (sum != magicSum) return false;
    }

    // Diagonals
    int d1 = 0, d2 = 0;
    for (int i = 0; i < n; i++) {
        d1 += sq[i][i];
        d2 += sq[i][n - i - 1];
    }

    return (d1 == magicSum && d2 == magicSum);
}

// Odd Order (Siamese Method)
void oddMagicSquare(int sq[50][50], int n) {
    int i = 0, j = n / 2;

    for (int num = 1; num <= n * n; num++) {
        sq[i][j] = num;

        int newi = (i - 1 + n) % n;
        int newj = (j + 1) % n;

        if (sq[newi][newj] == 0)
            i = newi, j = newj;
        else
            i = (i + 1) % n;
    }
}

// Doubly Even (n % 4 == 0)
void doublyEvenMagicSquare(int sq[50][50], int n) {
    int num = 1;
    int rev = n * n;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if ((i % 4 == j % 4) || ((i + j) % 4 == 3))
                sq[i][j] = rev--;
            else
                sq[i][j] = num++;
        }
    }
}

// Singly Even (n % 4 == 2)
void singlyEvenMagicSquare(int sq[50][50], int n) {
    int half = n / 2;
    int sub[50][50] = {0};
    int subSize = half * half;

    // Fill sub square using odd method
    oddMagicSquare(sub, half);

    // Place 4 sub-squares
    for (int i = 0; i < half; i++) {
        for (int j = 0; j < half; j++) {
            sq[i][j] = sub[i][j];
            sq[i][j + half] = sub[i][j] + 2 * subSize;
            sq[i + half][j] = sub[i][j] + 3 * subSize;
            sq[i + half][j + half] = sub[i][j] + subSize;
        }
    }

    // Swap columns
    int k = (n - 2) / 4;

    for (int i = 0; i < half; i++) {
        for (int j = 0; j < k; j++)
            swap(sq[i][j], sq[i + half][j]);

        for (int j = n - k + 1; j < n; j++)
            swap(sq[i][j], sq[i + half][j]);
    }

    // Middle column additional swap
    swap(sq[half / 2][k], sq[half + half / 2][k]);
}

int main() {
    int n, square[50][50] = {0};

    cout << "Enter order of Magic Square (n): ";
    cin >> n;

    if (n < 3) {
        cout << "Magic square not possible for n < 3!";
        return 0;
    }

    // Select method based on n
    if (n % 2 == 1)
        oddMagicSquare(square, n);
    else if (n % 4 == 0)
        doublyEvenMagicSquare(square, n);
    else
        singlyEvenMagicSquare(square, n);

    cout << "\nMagic Square of order " << n << ":\n\n";
    printSquare(square, n);

    cout << "\nVerification: ";
    if (verifyMagic(square, n))
        cout << "Magic Square is VALID ?";
    else
        cout << "NOT a Magic Square ?";

    cout << endl;
    return 0;
}

