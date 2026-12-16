// Implement basic string operations such as length calculation,
// copy, reverse, and concatenation using character single dimensional arrays without
// using built-in string library functions.

#include <iostream>
using namespace std;

int main()
{
    char str1[100], str2[100];
    char copy[100], reverse[100], concat[200];

    int i, j, len = 0;

    // Input two strings
    cout << "Enter first string: ";
    cin >> str1;

    cout << "Enter second string: ";
    cin >> str2;

    // 1. Length of string
    for(i = 0; str1[i] != '\0'; i++)
    {
        len++;
    }

    cout << "\nLength of first string: " << len;

    // 2. Copy string
    for(i = 0; str1[i] != '\0'; i++)
    {
        copy[i] = str1[i];
    }
    copy[i] = '\0';

    cout << "\nCopied string: " << copy;

    // 3. Reverse string
    for(i = 0; str1[i] != '\0'; i++)
    {
        len = i + 1;
    }

    for(i = 0; i < len; i++)
    {
        reverse[i] = str1[len - i - 1];
    }
    reverse[i] = '\0';

    cout << "\nReversed string: " << reverse;

    // 4. Concatenation
    for(i = 0; str1[i] != '\0'; i++)
    {
        concat[i] = str1[i];
    }

    for(j = 0; str2[j] != '\0'; j++)
    {
        concat[i + j] = str2[j];
    }

    concat[i + j] = '\0';

    cout << "\nConcatenated string: " << concat;

    return 0;
}
