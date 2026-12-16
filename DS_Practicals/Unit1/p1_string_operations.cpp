// Assignment 1 - Problem 1
// Implement basic string operations such as length calculation, copy, reverse,
// and concatenation using character single dimensional arrays without using
// built-in string library functions.
//
// Time Complexity:
//   - Length / Copy / Reverse: O(n), where n is string length
//   - Concatenation: O(n + m), where n and m are lengths of the two strings
// Space Complexity: O(n + m) for storing the output character arrays

#include <iostream>
using namespace std;

int stringLength(char str[])
{
    int len = 0;
    while (str[len] != '\0')
    {
        len++;
    }
    return len;
}

void stringCopy(char dest[], char src[])
{
    int i = 0;
    while (src[i] != '\0')
    {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

void stringReverse(char rev[], char src[])
{
    int len = stringLength(src);
    for (int i = 0; i < len; i++)
    {
        rev[i] = src[len - 1 - i];
    }
    rev[len] = '\0';
}

void stringConcat(char result[], char str1[], char str2[])
{
    int i = 0, j = 0;
    while (str1[i] != '\0')
    {
        result[i] = str1[i];
        i++;
    }
    while (str2[j] != '\0')
    {
        result[i] = str2[j];
        i++;
        j++;
    }
    result[i] = '\0';
}

int main()
{
    char str1[100], str2[100];
    char copyStr[100], revStr[100], concatStr[200];

    cout << "Enter first string: ";
    cin.getline(str1, 100);

    cout << "Enter second string: ";
    cin.getline(str2, 100);

    // 1. Length calculation
    cout << "\nLength of first string: " << stringLength(str1);
    cout << "\nLength of second string: " << stringLength(str2);

    // 2. Copy
    stringCopy(copyStr, str1);
    cout << "\nCopied first string: " << copyStr;

    // 3. Reverse
    stringReverse(revStr, str1);
    cout << "\nReversed first string: " << revStr;

    // 4. Concatenation
    stringConcat(concatStr, str1, str2);
    cout << "\nConcatenated string: " << concatStr << endl;

    return 0;
}
