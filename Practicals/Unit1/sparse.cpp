// Develop a program to identify and efficiently store a sparse matrix 
// using compact representation and perform basic operations 
// like display and simple transpose.

#include <iostream>
using namespace std;

int main()
{
    int a[10][10], s[100][3], t[100][3];
    int r, c, i, j, k = 1;
    int zero = 0, nonzero = 0;

    cout << "Enter number of rows and columns: ";
    cin >> r >> c;

    cout << "Enter matrix elements:\n";

    for(i = 0; i < r; i++)
    {
        for(j = 0; j < c; j++)
        {
            cin >> a[i][j];

            if(a[i][j] == 0)
                zero++;
            else
                nonzero++;
        }
    }

    // Check sparse matrix
    if(zero <= nonzero)
    {
        cout << "Matrix is not sparse.";
        return 0;
    }

    cout << "\nMatrix is Sparse.";

    // Create compact representation
    s[0][0] = r;
    s[0][1] = c;
    s[0][2] = nonzero;

    for(i = 0; i < r; i++)
    {
        for(j = 0; j < c; j++)
        {
            if(a[i][j] != 0)
            {
                s[k][0] = i;
                s[k][1] = j;
                s[k][2] = a[i][j];
                k++;
            }
        }
    }

    // Display compact representation
    cout << "\n\nCompact Representation:\n";
    cout << "Row\tColumn\tValue\n";

    for(i = 0; i <= nonzero; i++)
    {
        for(j = 0; j < 3; j++)
        {
            cout << s[i][j] << "\t";
        }
        cout << endl;
    }

    // Simple Transpose
    t[0][0] = c;
    t[0][1] = r;
    t[0][2] = nonzero;

    k = 1;

    for(i = 0; i < c; i++)
    {
        for(j = 1; j <= nonzero; j++)
        {
            if(s[j][1] == i)
            {
                t[k][0] = s[j][1];
                t[k][1] = s[j][0];
                t[k][2] = s[j][2];
                k++;
            }
        }
    }

    // Display transpose
    cout << "\nSimple Transpose:\n";
    cout << "Row\tColumn\tValue\n";

    for(i = 0; i <= nonzero; i++)
    {
        for(j = 0; j < 3; j++)
        {
            cout << t[i][j] << "\t";
        }
        cout << endl;
    }

    return 0;
}
