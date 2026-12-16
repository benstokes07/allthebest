// Assignment 7 - Problem 1
// Develop a menu-driven C++ program to implement a Max Heap using an array.
// Operations: Insert an element, Delete the root element, Display heap elements,
// Find the maximum element.
//
// Time Complexity:
//   - Insert / Delete Root: O(log n)
//   - Find Maximum: O(1)
//   - Display Heap: O(n)
// Space Complexity: O(n) for storing heap elements in an array

#include <iostream>
using namespace std;

int heap[100];
int n = 0;

void insertElement(int val)
{
    n++;
    int i = n;
    heap[i] = val;

    while (i > 1 && heap[i] > heap[i / 2])
    {
        swap(heap[i], heap[i / 2]);
        i = i / 2;
    }
    cout << "Inserted " << val << " into Max Heap.\n";
}

void deleteRoot()
{
    if (n == 0)
    {
        cout << "Heap is empty!\n";
        return;
    }
    cout << "Deleted root element: " << heap[1] << endl;
    heap[1] = heap[n];
    n--;

    int i = 1;
    while (2 * i <= n)
    {
        int largest = 2 * i;
        if (largest + 1 <= n && heap[largest + 1] > heap[largest])
            largest++;

        if (heap[i] < heap[largest])
        {
            swap(heap[i], heap[largest]);
            i = largest;
        }
        else
            break;
    }
}

void displayHeap()
{
    if (n == 0)
    {
        cout << "Heap is empty!\n";
        return;
    }
    cout << "Max Heap elements: ";
    for (int i = 1; i <= n; i++)
        cout << heap[i] << " ";
    cout << endl;
}

void findMax()
{
    if (n == 0)
        cout << "Heap is empty!\n";
    else
        cout << "Maximum element: " << heap[1] << endl;
}

int main()
{
    int choice, val;
    do
    {
        cout << "\n=== Max Heap Menu ===";
        cout << "\n1. Insert Element";
        cout << "\n2. Delete Root Element";
        cout << "\n3. Display Heap Elements";
        cout << "\n4. Find Maximum Element";
        cout << "\n5. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter value: ";
            cin >> val;
            insertElement(val);
            break;
        case 2:
            deleteRoot();
            break;
        case 3:
            displayHeap();
            break;
        case 4:
            findMax();
            break;
        case 5:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 5);

    return 0;
}
