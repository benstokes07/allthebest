// Assignment 3 - Problem 3
// Given a postfix expression (Reverse Polish Notation) consisting of single-digit
// operands and binary operators (+, -, *, /), evaluate the expression using stack
// and return its result.
//
// Time Complexity: O(n), where n is the length of the postfix expression
// Space Complexity: O(n) for the operand stack

#include <iostream>
#include <stack>
#include <string>
#include <cctype>
using namespace std;

int evaluatePostfix(string expr)
{
    stack<int> s;

    for (int i = 0; i < (int)expr.length(); i++)
    {
        char ch = expr[i];

        if (isdigit(ch))
        {
            s.push(ch - '0');
        }
        else
        {
            int val2 = s.top(); s.pop();
            int val1 = s.top(); s.pop();

            switch (ch)
            {
            case '+': s.push(val1 + val2); break;
            case '-': s.push(val1 - val2); break;
            case '*': s.push(val1 * val2); break;
            case '/':
                if (val2 == 0)
                {
                    cout << "Division by zero error!\n";
                    return 0;
                }
                s.push(val1 / val2);
                break;
            default:
                cout << "Invalid operator: " << ch << endl;
                return 0;
            }
        }
    }
    return s.top();
}

int main()
{
    string postfix;
    cout << "Enter postfix expression (single-digit operands, e.g., 23*54*+9-): ";
    cin >> postfix;

    int result = evaluatePostfix(postfix);
    cout << "Evaluated Result: " << result << endl;

    return 0;
}
