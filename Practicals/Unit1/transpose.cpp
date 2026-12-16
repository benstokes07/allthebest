// Develop a program to compute the fast transpose of a sparse matrix
// using its compact (triplet) representation efficiently.

#include <iostream>
using namespace std;

int main()
{
    int a[10][10], s[100][3], t[100][3];
    int count[10] = {0}, pos[10];
    int r, c, i, j, k = 1;
    int zero = 0, nonzero = 0;

    cout << "Enter rows and columns: ";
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

    // Check whether matrix is sparse
    if(zero <= nonzero)
    {
        cout << "Matrix is not sparse.";
        return 0;
    }

    // Create triplet representation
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

    // Display original triplet
    cout << "\nOriginal Triplet:\n";
    cout << "Row\tCol\tValue\n";

    for(i = 0; i <= nonzero; i++)
    {
        for(j = 0; j < 3; j++)
            cout << s[i][j] << "\t";

        cout << endl;
    }

    // Fast Transpose
    t[0][0] = c;
    t[0][1] = r;
    t[0][2] = nonzero;

    // Count non-zero elements in each column
    for(i = 1; i <= nonzero; i++)
    {
        count[s[i][1]]++;
    }

    // Find starting positions
    pos[0] = 1;

    for(i = 1; i < c; i++)
    {
        pos[i] = pos[i - 1] + count[i - 1];
    }

    // Place elements in transposed matrix
    for(i = 1; i <= nonzero; i++)
    {
        j = pos[s[i][1]]++;

        t[j][0] = s[i][1];
        t[j][1] = s[i][0];
        t[j][2] = s[i][2];
    }

    // Display fast transpose
    cout << "\nFast Transpose:\n";
    cout << "Row\tCol\tValue\n";

    for(i = 0; i <= nonzero; i++)
    {
        for(j = 0; j < 3; j++)
            cout << t[i][j] << "\t";

        cout << endl;
    }

    return 0;
}
