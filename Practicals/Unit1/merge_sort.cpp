// Write a program to arrange the list of employees as per the average of their height and weight 
// by using Merge sorting method. 

#include <iostream>
using namespace std;

struct Employee
{
    char name[30];
    float height, weight, avg;
};

// Merge two sorted parts
void merge(Employee a[], int low, int mid, int high)
{
    Employee temp[100];
    int i = low;
    int j = mid + 1;
    int k = low;

    while(i <= mid && j <= high)
    {
        if(a[i].avg <= a[j].avg)
            temp[k++] = a[i++];
        else
            temp[k++] = a[j++];
    }

    while(i <= mid)
        temp[k++] = a[i++];

    while(j <= high)
        temp[k++] = a[j++];

    for(i = low; i <= high; i++)
        a[i] = temp[i];
}

// Merge Sort function
void mergeSort(Employee a[], int low, int high)
{
    if(low < high)
    {
        int mid = (low + high) / 2;

        mergeSort(a, low, mid);
        mergeSort(a, mid + 1, high);

        merge(a, low, mid, high);
    }
}

int main()
{
    Employee e[100];
    int n;

    cout << "Enter number of employees: ";
    cin >> n;

    for(int i = 0; i < n; i++)
    {
        cout << "\nEnter name, height and weight: ";
        cin >> e[i].name >> e[i].height >> e[i].weight;

        e[i].avg = (e[i].height + e[i].weight) / 2;
    }

    mergeSort(e, 0, n - 1);

    cout << "\nEmployees sorted by average:\n";
    cout << "Name\tHeight\tWeight\tAverage\n";

    for(int i = 0; i < n; i++)
    {
        cout << e[i].name << "\t"
             << e[i].height << "\t"
             << e[i].weight << "\t"
             << e[i].avg << endl;
    }

    return 0;
}
