// Assignment 1 - Problem 3
// Develop a program to compute the fast transpose of a sparse matrix using
// its compact (triplet) representation efficiently.
//
// Time Complexity: O(cols + t), where cols is number of columns and t is non-zero elements
// Space Complexity: O(cols + t) for rowTerms, startingPos, and transposed triplet array

#include <iostream>
using namespace std;

struct Triplet
{
    int row;
    int col;
    int val;
};

void displayTriplet(Triplet t[])
{
    int total = t[0].val;
    cout << "\nRow\tCol\tValue\n";
    for (int i = 0; i <= total; i++)
    {
        cout << t[i].row << "\t" << t[i].col << "\t" << t[i].val << endl;
    }
}

void fastTranspose(Triplet a[], Triplet b[])
{
    int rows = a[0].row;
    int cols = a[0].col;
    int nonZero = a[0].val;

    b[0].row = cols;
    b[0].col = rows;
    b[0].val = nonZero;

    if (nonZero == 0)
        return;

    int rowTerms[100] = {0};
    int startingPos[100] = {0};

    for (int i = 1; i <= nonZero; i++)
    {
        rowTerms[a[i].col]++;
    }

    startingPos[0] = 1;
    for (int i = 1; i < cols; i++)
    {
        startingPos[i] = startingPos[i - 1] + rowTerms[i - 1];
    }

    for (int i = 1; i <= nonZero; i++)
    {
        int pos = startingPos[a[i].col]++;
        b[pos].row = a[i].col;
        b[pos].col = a[i].row;
        b[pos].val = a[i].val;
    }
}

int main()
{
    Triplet a[100], b[100];

    cout << "Enter total rows, columns, and number of non-zero elements: ";
    cin >> a[0].row >> a[0].col >> a[0].val;

    cout << "Enter triplet entries (row col value):\n";
    for (int i = 1; i <= a[0].val; i++)
    {
        cin >> a[i].row >> a[i].col >> a[i].val;
    }

    cout << "\nOriginal Sparse Matrix (Triplet):";
    displayTriplet(a);

    fastTranspose(a, b);
    cout << "\nFast Transpose (Triplet):";
    displayTriplet(b);

    return 0;
}
