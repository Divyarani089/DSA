#include <iostream>
using namespace std;

// Function to calculate length
int stringLength(char str[]) {
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

// Function to copy string
void stringCopy(char dest[], char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

// Function to reverse string
void stringReverse(char str[]) {
    int len = stringLength(str);
    int start = 0, end = len - 1;

    while (start < end) {
        char temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

// Function for concatenation
void stringConcat(char str1[], char str2[]) {
    int i = stringLength(str1);
    int j = 0;

    while (str2[j] != '\0') {
        str1[i] = str2[j];
        i++;
        j++;
    }
    str1[i] = '\0';
}

int main() {
    char str1[100], str2[100], copyStr[100];

    cout << "Enter first string: ";
    cin >> str1;

    cout << "Enter second string: ";
    cin >> str2;

    // Length
    cout << "\nLength of first string: " << stringLength(str1);
    cout << "\nLength of second string: " << stringLength(str2);

    // Copy
    stringCopy(copyStr, str1);
    cout << "\n\nCopied string (str1 -> copyStr): " << copyStr;

    // Reverse
    stringReverse(str1);
    cout << "\nReversed first string: " << str1;

    // Concatenate
    stringConcat(copyStr, str2);
    cout << "\nConcatenation of copyStr + str2: " << copyStr << endl;

    return 0;
}

