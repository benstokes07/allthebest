// Assignment 3 - Problem 2
// Convert given infix expression Eg. a-b*c-d/e+f into postfix form using stack
// and show the operations step by step.
//
// Time Complexity: O(n) for expression conversion (O(n^2) including step-by-step stack print)
// Space Complexity: O(n) for the operator stack and postfix string, where n is expression length

#include <iostream>
#include <stack>
#include <string>
#include <cctype>
using namespace std;

int precedence(char ch)
{
    if (ch == '^')
        return 3;
    if (ch == '*' || ch == '/')
        return 2;
    if (ch == '+' || ch == '-')
        return 1;
    return 0;
}

string stackToString(stack<char> s)
{
    string res = "";
    while (!s.empty())
    {
        res = s.top() + res;
        s.pop();
    }
    return res.empty() ? "EMPTY" : res;
}

int main()
{
    string infix, postfix = "";
    stack<char> s;

    cout << "Enter infix expression (e.g., a-b*c-d/e+f): ";
    cin >> infix;

    cout << "\nStep-by-Step Conversion:\n";
    cout << "Char\tStack\t\tPostfix\n";
    cout << "----------------------------------------\n";

    for (int i = 0; i < (int)infix.length(); i++)
    {
        char ch = infix[i];

        if (isalnum(ch))
        {
            postfix += ch;
        }
        else if (ch == '(')
        {
            s.push(ch);
        }
        else if (ch == ')')
        {
            while (!s.empty() && s.top() != '(')
            {
                postfix += s.top();
                s.pop();
            }
            if (!s.empty())
                s.pop();
        }
        else
        {
            while (!s.empty() && precedence(s.top()) >= precedence(ch))
            {
                postfix += s.top();
                s.pop();
            }
            s.push(ch);
        }

        cout << ch << "\t" << stackToString(s) << "\t\t" << postfix << endl;
    }

    while (!s.empty())
    {
        postfix += s.top();
        s.pop();
        cout << "END\t" << stackToString(s) << "\t\t" << postfix << endl;
    }

    cout << "\nFinal Postfix Expression: " << postfix << endl;
    return 0;
}
