// Assignment 1 - Problem 4
// Write a program to input marks of n students. Sort the marks in ascending order
// using the Quick Sort algorithm without using built-in library functions and analyse
// the sorting algorithm pass by pass. Find the minimum and maximum marks using
// Divide and Conquer (recursively).
//
// Time Complexity:
//   - Quick Sort: Best/Average O(n log n), Worst O(n^2)
//   - Divide & Conquer Min/Max: O(n)
// Space Complexity:
//   - Quick Sort recursion stack: O(log n) average, O(n) worst case
//   - Divide & Conquer Min/Max recursion stack: O(log n)

#include <iostream>
using namespace std;

int passCount = 0;

void displayArray(int arr[], int n)
{
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

int partition(int arr[], int low, int high, int n)
{
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (arr[j] <= pivot)
        {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }

    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;

    passCount++;
    cout << "Pass " << passCount << " (pivot = " << pivot << "): ";
    displayArray(arr, n);

    return i + 1;
}

void quickSort(int arr[], int low, int high, int n)
{
    if (low < high)
    {
        int p = partition(arr, low, high, n);
        quickSort(arr, low, p - 1, n);
        quickSort(arr, p + 1, high, n);
    }
}

// Recursive Divide and Conquer to find Min and Max
void findMinMax(int arr[], int low, int high, int &mn, int &mx)
{
    if (low == high)
    {
        mn = mx = arr[low];
        return;
    }
    if (high == low + 1)
    {
        if (arr[low] < arr[high])
        {
            mn = arr[low];
            mx = arr[high];
        }
        else
        {
            mn = arr[high];
            mx = arr[low];
        }
        return;
    }

    int mid = (low + high) / 2;
    int min1, max1, min2, max2;

    findMinMax(arr, low, mid, min1, max1);
    findMinMax(arr, mid + 1, high, min2, max2);

    mn = (min1 < min2) ? min1 : min2;
    mx = (max1 > max2) ? max1 : max2;
}

int main()
{
    int n, marks[100];

    cout << "Enter number of students: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Invalid number of students.\n";
        return 0;
    }

    cout << "Enter marks of " << n << " students:\n";
    for (int i = 0; i < n; i++)
        cin >> marks[i];

    int minMarks, maxMarks;
    findMinMax(marks, 0, n - 1, minMarks, maxMarks);

    cout << "\n--- Quick Sort Pass-by-Pass Analysis ---\n";
    quickSort(marks, 0, n - 1, n);

    cout << "\nSorted Marks (Ascending): ";
    displayArray(marks, n);

    cout << "Minimum Marks (Divide & Conquer): " << minMarks << endl;
    cout << "Maximum Marks (Divide & Conquer): " << maxMarks << endl;

    return 0;
}
