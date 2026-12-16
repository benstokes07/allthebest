// Develop a program to perform Heap Sort on a list of integers.
// The program should:
// 	Build Max Heap 
// 	Perform Heap Sort 
// 	Display intermediate heap after each pass 
// 	Count number of comparisons and swaps 


#include <iostream>
using namespace std;

int comparisons = 0, swaps = 0;

// Swap two elements
void swap(int &a, int &b)
{
    int temp = a;
    a = b;
    b = temp;
    swaps++;
}

// Build Max Heap
void heapify(int a[], int n, int i)
{
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n)
    {
        comparisons++;
        if (a[left] > a[largest])
            largest = left;
    }

    if (right < n)
    {
        comparisons++;
        if (a[right] > a[largest])
            largest = right;
    }

    if (largest != i)
    {
        swap(a[i], a[largest]);
        heapify(a, n, largest);
    }
}

// Heap Sort
void heapSort(int a[], int n)
{
    // Build Max Heap
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(a, n, i);

    cout << "\nMax Heap: ";
    for (int i = 0; i < n; i++)
        cout << a[i] << " ";

    // Sorting
    for (int i = n - 1; i > 0; i--)
    {
        swap(a[0], a[i]);

        heapify(a, i, 0);

        cout << "\nAfter Pass: ";
        for (int j = 0; j < n; j++)
            cout << a[j] << " ";
    }
}

int main()
{
    int a[100], n;

    cout << "Enter number of elements: ";
    cin >> n;

    cout << "Enter elements: ";
    for (int i = 0; i < n; i++)
        cin >> a[i];

    heapSort(a, n);

    cout << "\n\nSorted Array: ";
    for (int i = 0; i < n; i++)
        cout << a[i] << " ";

    cout << "\nTotal Comparisons: " << comparisons;
    cout << "\nTotal Swaps: " << swaps;

    return 0;
}
