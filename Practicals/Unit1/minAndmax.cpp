//Minimum and Maximum using Divide and Conquer

#include <iostream>
using namespace std;

// Function to find minimum and maximum
void minMax(int a[], int low, int high, int &mn, int &mx)
{
    // Base case: Only one element
    if(low == high)
    {
        mn = mx = a[low];
        return;
    }

    // Divide array into two halves
    int mid = (low + high) / 2;

    int min1, max1, min2, max2;

    // Find min and max in left half
    minMax(a, low, mid, min1, max1);

    // Find min and max in right half
    minMax(a, mid + 1, high, min2, max2);

    // Combine the results
    if(min1 < min2)
        mn = min1;
    else
        mn = min2;

    if(max1 > max2)
        mx = max1;
    else
        mx = max2;
}

int main()
{
    int n, a[100];
    int mn, mx;

    cout << "Enter number of students: ";
    cin >> n;

    cout << "Enter marks:\n";

    for(int i = 0; i < n; i++)
    {
        cin >> a[i];
    }

    minMax(a, 0, n - 1, mn, mx);

    cout << "\nMinimum marks: " << mn;
    cout << "\nMaximum marks: " << mx;

    return 0;
}
