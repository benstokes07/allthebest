// Assignment 7 - Problem 3
// Develop a program to perform Heap Sort on a list of integers.
// The program should:
// - Build Max Heap
// - Perform Heap Sort
// - Display intermediate heap after each pass
// - Count number of comparisons and swaps
//
// Time Complexity:
//   - Build Max Heap: O(n)
//   - Heap Sort (Best / Average / Worst): O(n log n)
// Space Complexity: O(1) auxiliary space (in-place sorting) + O(log n) recursion stack for heapify

#include <iostream>
using namespace std;

int comparisons = 0;
int swapsCount = 0;

void displayArray(int arr[], int n)
{
    for (int i = 0; i < n; i++)
        cout << arr[i] << " ";
    cout << endl;
}

void heapify(int arr[], int n, int i)
{
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n)
    {
        comparisons++;
        if (arr[left] > arr[largest])
            largest = left;
    }

    if (right < n)
    {
        comparisons++;
        if (arr[right] > arr[largest])
            largest = right;
    }

    if (largest != i)
    {
        swap(arr[i], arr[largest]);
        swapsCount++;
        heapify(arr, n, largest);
    }
}

void heapSort(int arr[], int n)
{
    // Build Max Heap
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(arr, n, i);

    cout << "\nMax Heap built: ";
    displayArray(arr, n);

    // Extract elements one by one
    int pass = 1;
    for (int i = n - 1; i > 0; i--)
    {
        swap(arr[0], arr[i]);
        swapsCount++;
        heapify(arr, i, 0);

        cout << "After Pass " << pass++ << ": ";
        displayArray(arr, n);
    }
}

int main()
{
    int n, arr[100];

    cout << "Enter number of integers: ";
    cin >> n;

    cout << "Enter elements:\n";
    for (int i = 0; i < n; i++)
        cin >> arr[i];

    heapSort(arr, n);

    cout << "\nSorted Array: ";
    displayArray(arr, n);
    cout << "Total Comparisons: " << comparisons << endl;
    cout << "Total Swaps: " << swapsCount << endl;

    return 0;
}
