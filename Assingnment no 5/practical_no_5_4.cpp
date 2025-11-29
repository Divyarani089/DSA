#include <iostream>
#include <stack>
#include <string>
using namespace std;

bool isBalanced(string s) {
    stack<char> st;

    for (int i = 0; i < s.length(); i++) {
        char ch = s[i];

        // If opening bracket, push to stack
        if (ch == '(' || ch == '{' || ch == '[') {
            st.push(ch);
        } else {
            // If stack is empty or top doesn't match, return false
            if (st.empty()) return false;

            char top = st.top();
            if ((ch == ')' && top != '(') ||
                (ch == '}' && top != '{') ||
                (ch == ']' && top != '[')) {
                return false;
            }

            // Matching bracket found, pop it
            st.pop();
        }
    }

    // If stack is empty, all brackets matched
    return st.empty();
}

int main() {
    string str;
    cout << "Enter the parentheses string: ";
    cin >> str;

    if (isBalanced(str))
        cout << "Balanced\n";
    else
        cout << "Not Balanced\n";

    return 0;
}

