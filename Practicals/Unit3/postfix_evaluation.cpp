// You are given a postfix expression (also known as Reverse Polish Notation) 
// consisting of single-digit operands and binary operators (+, -,  , /). 
// Your task is to evaluate the expression using stack and return its result.


#include <iostream>
#include <stack>
#include <string>
using namespace std;

int main()
{
    string postfix;
    stack<int> s;

    cout << "Enter postfix expression: ";
    cin >> postfix;

    for (int i = 0; i < postfix.length(); i++)
    {
        char ch = postfix[i];

        if (ch >= '0' && ch <= '9')
        {
            s.push(ch - '0');
        }
        else
        {
            int b = s.top();
            s.pop();

            int a = s.top();
            s.pop();

            switch (ch)
            {
                case '+': s.push(a + b); break;
                case '-': s.push(a - b); break;
                case '*': s.push(a * b); break;
                case '/': s.push(a / b); break;
            }
        }
    }

    cout << "Result = " << s.top();

    return 0;
}

