// Assignment 1 - Problem 5
// Write a program to arrange the list of employees as per the average of their
// height and weight by using Merge sorting method. Analyze the time complexity
// and justify why algorithm will take less time to sort the list.
//
// Time Complexity: Best / Average / Worst Case = O(n log n)
// Space Complexity: O(n) auxiliary space for temporary L and R merge arrays + O(log n) recursion stack

#include <iostream>
#include <string>
using namespace std;

struct Employee
{
    string name;
    float height;
    float weight;
    float avg;
};

void merge(Employee arr[], int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    Employee L[100], R[100];

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2)
    {
        if (L[i].avg <= R[j].avg)
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }

    while (i < n1)
        arr[k++] = L[i++];

    while (j < n2)
        arr[k++] = R[j++];
}

void mergeSort(Employee arr[], int left, int right)
{
    if (left < right)
    {
        int mid = (left + right) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

int main()
{
    int n;
    Employee emp[100];

    cout << "Enter number of employees: ";
    cin >> n;

    for (int i = 0; i < n; i++)
    {
        cout << "\nEmployee " << i + 1 << " Name: ";
        cin >> emp[i].name;
        cout << "Height: ";
        cin >> emp[i].height;
        cout << "Weight: ";
        cin >> emp[i].weight;
        emp[i].avg = (emp[i].height + emp[i].weight) / 2.0f;
    }

    mergeSort(emp, 0, n - 1);

    cout << "\nEmployees sorted by average of height and weight:\n";
    cout << "Name\tHeight\tWeight\tAverage\n";
    for (int i = 0; i < n; i++)
    {
        cout << emp[i].name << "\t"
             << emp[i].height << "\t"
             << emp[i].weight << "\t"
             << emp[i].avg << endl;
    }

    cout << "\n--- Time Complexity Analysis ---\n";
    cout << "Best / Average / Worst Case: O(n log n)\n";
    cout << "Justification: Merge Sort divides the list into halves (log n levels)\n"
         << "and merges them in linear time O(n) at each level, avoiding O(n^2)\n"
         << "comparisons of simple sorts like Bubble/Insertion/Selection sort.\n";

    return 0;
}
