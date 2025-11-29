#include <iostream>
#include <stack>
#include <string>
using namespace std;

// Function to return precedence of operators
int precedence(char op) {
    if (op == '*' || op == '/')
        return 2;
    else if (op == '+' || op == '-')
        return 1;
    else
        return 0;
}

// Function to check if character is operator
bool isOperator(char ch) {
    return ch == '+' || ch == '-' || ch == '*' || ch == '/';
}

// Function to convert infix to postfix with step-by-step display
void infixToPostfix(const string& infix) {
    stack<char> s;
    string postfix = "";

    cout << "Step-by-step conversion:\n";
    cout << "Infix: " << infix << "\n\n";

    // Classic for loop instead of range-based for
    for (size_t i = 0; i < infix.length(); i++) {
        char ch = infix[i];
        if (isalnum(ch)) { // Operand
            postfix += ch;
            cout << "Read operand '" << ch << "' -> Add to postfix: " << postfix << "\n";
        }
        else if (isOperator(ch)) { // Operator
            cout << "Read operator '" << ch << "'\n";
            while (!s.empty() && precedence(s.top()) >= precedence(ch)) {
                cout << "  Pop '" << s.top() << "' from stack -> Add to postfix\n";
                postfix += s.top();
                s.pop();
            }
            s.push(ch);
            cout << "  Push '" << ch << "' onto stack\n";
        }
    }

    // Pop remaining operators from stack
    while (!s.empty()) {
        cout << "Pop remaining '" << s.top() << "' from stack -> Add to postfix\n";
        postfix += s.top();
        s.pop();
    }

    cout << "\nFinal Postfix Expression: " << postfix << "\n";
}

int main() {
    string infix = "a-b*c-d/e+f";
    infixToPostfix(infix);
    return 0;
}

