// Assignment 1 - Problem 2
// Develop a program to identify and efficiently store a sparse matrix using
// compact representation and perform basic operations like display and simple transpose.
//
// Time Complexity:
//   - Sparse matrix creation: O(r * c)
//   - Display triplet: O(t), where t is number of non-zero elements
//   - Simple transpose: O(c * t)
// Space Complexity: O(r * c + t) for input matrix and triplet arrays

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

void simpleTranspose(Triplet a[], Triplet b[])
{
    int rows = a[0].row;
    int cols = a[0].col;
    int nonZero = a[0].val;

    b[0].row = cols;
    b[0].col = rows;
    b[0].val = nonZero;

    int k = 1;
    for (int c = 0; c < cols; c++)
    {
        for (int i = 1; i <= nonZero; i++)
        {
            if (a[i].col == c)
            {
                b[k].row = a[i].col;
                b[k].col = a[i].row;
                b[k].val = a[i].val;
                k++;
            }
        }
    }
}

int main()
{
    int mat[20][20], r, c;
    int zeroCount = 0, nonZeroCount = 0;

    cout << "Enter number of rows and columns: ";
    cin >> r >> c;

    cout << "Enter matrix elements:\n";
    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            cin >> mat[i][j];
            if (mat[i][j] == 0)
                zeroCount++;
            else
                nonZeroCount++;
        }
    }

    if (zeroCount > (r * c) / 2)
        cout << "\nThe given matrix is a Sparse Matrix.\n";
    else
        cout << "\nThe given matrix is NOT a Sparse Matrix (storing in compact form anyway).\n";

    Triplet sparse[100], trans[100];
    sparse[0].row = r;
    sparse[0].col = c;
    sparse[0].val = nonZeroCount;

    int k = 1;
    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            if (mat[i][j] != 0)
            {
                sparse[k].row = i;
                sparse[k].col = j;
                sparse[k].val = mat[i][j];
                k++;
            }
        }
    }

    cout << "\nCompact (Triplet) Representation:";
    displayTriplet(sparse);

    simpleTranspose(sparse, trans);
    cout << "\nSimple Transpose (Triplet Representation):";
    displayTriplet(trans);

    return 0;
}
