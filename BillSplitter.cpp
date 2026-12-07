#include <iostream>
#include <string>
#include <iomanip>

#include "../include/BillSplitter.h"
#include "../include/Stack.h"

using namespace std;

namespace {

bool isDigitChar(char c) {
    return c >= '0' && c <= '9';
}

bool isSpaceChar(char c) {
    return c == ' ' || c == '\t' || c == '\n' ||
           c == '\r' || c == '\f' || c == '\v';
}

string trim(const string& s) {
    size_t start = 0;
    while (start < s.size() && isSpaceChar(s[start])) start++;

    size_t end = s.size();
    while (end > start && isSpaceChar(s[end - 1])) end--;

    return s.substr(start, end - start);
}

const string COLOR_RESET = "\033[0m";
const string COLOR_GREEN = "\033[32m";
const string COLOR_RED = "\033[31m";
const string COLOR_YELLOW = "\033[33m";

class Token {
public:
    bool isNumber;
    double number;
    char op;
};

int tokenize(const string& expr, Token tokens[], int maxTokens) {
    int count = 0;
    size_t i = 0;

    while (i < expr.size() && count < maxTokens) {
        char c = expr[i];

        if (isSpaceChar(c)) {
            i++;
            continue;
        }

        if (isDigitChar(c) || c == '.') {
            string numStr;

            while (i < expr.size() &&
                   (isDigitChar(expr[i]) || expr[i] == '.')) {
                numStr += expr[i];
                i++;
            }

            try {
                tokens[count].isNumber = true;
                tokens[count].number = stod(numStr);
                count++;
            } catch (...) {
            }
        } else if (c == '+' || c == '-' || c == '*' ||
                   c == '/' || c == '(' || c == ')') {
            tokens[count].isNumber = false;
            tokens[count].op = c;
            count++;
            i++;
        } else {
            i++;
        }
    }

    return count;
}

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

int infixToPostfix(Token infix[], int infixCount,
                   Token postfix[], int maxTokens) {
    Stack<char> opStack;
    int postCount = 0;

    for (int i = 0; i < infixCount && postCount < maxTokens; i++) {
        Token t = infix[i];

        if (t.isNumber) {
            postfix[postCount++] = t;
        } else if (t.op == '(') {
            opStack.push('(');
        } else if (t.op == ')') {
            while (!opStack.isEmpty() &&
                   opStack.peek() != '(' &&
                   postCount < maxTokens) {
                Token opTok;
                opTok.isNumber = false;
                opTok.op = opStack.pop();
                postfix[postCount++] = opTok;
            }

            if (!opStack.isEmpty()) opStack.pop();
        } else {
            while (!opStack.isEmpty() &&
                   opStack.peek() != '(' &&
                   precedence(opStack.peek()) >= precedence(t.op) &&
                   postCount < maxTokens) {
                Token opTok;
                opTok.isNumber = false;
                opTok.op = opStack.pop();
                postfix[postCount++] = opTok;
            }

            opStack.push(t.op);
        }
    }

    while (!opStack.isEmpty() && postCount < maxTokens) {
        Token opTok;
        opTok.isNumber = false;
        opTok.op = opStack.pop();
        postfix[postCount++] = opTok;
    }

    return postCount;
}

bool evaluatePostfix(Token postfix[], int count, double& result) {
    Stack<double> valueStack;

    for (int i = 0; i < count; i++) {
        Token t = postfix[i];

        if (t.isNumber) {
            valueStack.push(t.number);
            continue;
        }

        if (valueStack.size() < 2) return false;

        double b = valueStack.pop();
        double a = valueStack.pop();
        double value = 0.0;

        switch (t.op) {
            case '+': value = a + b; break;
            case '-': value = a - b; break;
            case '*': value = a * b; break;
            case '/':
                if (b == 0.0) return false;
                value = a / b;
                break;
            default:
                return false;
        }

        valueStack.push(value);
    }

    if (valueStack.size() != 1) return false;

    result = valueStack.pop();
    return true;
}

}

void handleBillSplitter() {
    cout << "\nEnter a bill expression for the TOTAL bill "
            "(e.g. (2000 - 200) * 1.10): ";

    string expr;
    getline(cin, expr);
    expr = trim(expr);

    if (expr.empty()) {
        cout << COLOR_YELLOW << "Expression cannot be empty.\n"
             << COLOR_RESET;
        return;
    }

    const int MAX_TOKENS = 200;
    Token infixTokens[MAX_TOKENS];
    Token postfixTokens[MAX_TOKENS];

    int infixCount = tokenize(expr, infixTokens, MAX_TOKENS);
    if (infixCount == 0) {
        cout << COLOR_RED
             << "Invalid expression. No valid numbers or operators found.\n"
             << COLOR_RESET;
        return;
    }

    int postfixCount = infixToPostfix(
        infixTokens, infixCount, postfixTokens, MAX_TOKENS);

    cout << "\nPostfix form: ";
    for (int i = 0; i < postfixCount; i++) {
        if (postfixTokens[i].isNumber) {
            cout << postfixTokens[i].number << " ";
        } else {
            cout << postfixTokens[i].op << " ";
        }
    }
    cout << "\n";

    double total;
    if (!evaluatePostfix(postfixTokens, postfixCount, total)) {
        cout << COLOR_RED
             << "Invalid mathematical expression. Please check your input.\n"
             << COLOR_RESET;
        return;
    }

    cout << "\nEnter number of people to split the bill between: ";

    int numPeople;
    if (!(cin >> numPeople)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << COLOR_RED
             << "Invalid input. Please enter a whole number.\n"
             << COLOR_RESET;
        return;
    }

    cin.ignore(10000, '\n');

    if (numPeople <= 0) {
        cout << COLOR_RED
             << "Number of people must be greater than zero.\n"
             << COLOR_RESET;
        return;
    }

    double perPerson = total / numPeople;

    cout << fixed << setprecision(2);
    cout << COLOR_GREEN << "\n========== BILL SUMMARY ==========\n"
         << COLOR_RESET;
    cout << "Total Bill: " << total << "\n";
    cout << "Number of People: " << numPeople << "\n";
    cout << "Amount Per Person: " << perPerson << "\n";
}
