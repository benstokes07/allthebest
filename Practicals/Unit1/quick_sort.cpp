//quick_sort

#include <iostream>
using namespace std;

// Partition function
int partition(int a[], int low, int high)
{
    int pivot = a[high];
    int i = low - 1;

    for(int j = low; j < high; j++)
    {
        if(a[j] < pivot)
        {
            i++;

            int temp = a[i];
            a[i] = a[j];
            a[j] = temp;
        }
    }

    int temp = a[i + 1];
    a[i + 1] = a[high];
    a[high] = temp;

    return i + 1;
}

// Quick Sort function
void quickSort(int a[], int low, int high)
{
    if(low < high)
    {
        int p = partition(a, low, high);

        quickSort(a, low, p - 1);
        quickSort(a, p + 1, high);
    }
}

int main()
{
    int n, marks[100];

    cout << "Enter number of students: ";
    cin >> n;

    cout << "Enter marks:\n";

    for(int i = 0; i < n; i++)
    {
        cin >> marks[i];
    }

    quickSort(marks, 0, n - 1);

    cout << "\nMarks in ascending order:\n";

    for(int i = 0; i < n; i++)
    {
        cout << marks[i] << " ";
    }

    return 0;
}
