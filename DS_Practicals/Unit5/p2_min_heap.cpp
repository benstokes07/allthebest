// Assignment 7 - Problem 2
// Develop a menu-driven C++ program to implement a Min Heap using an array.
// Operations: Insert an element, Delete the root element, Display heap elements,
// Find the minimum / maximum element.
//
// Time Complexity:
//   - Insert / Delete Root: O(log n)
//   - Find Minimum: O(1)
//   - Find Maximum / Display Heap: O(n)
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

    while (i > 1 && heap[i] < heap[i / 2])
    {
        swap(heap[i], heap[i / 2]);
        i = i / 2;
    }
    cout << "Inserted " << val << " into Min Heap.\n";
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
        int smallest = 2 * i;
        if (smallest + 1 <= n && heap[smallest + 1] < heap[smallest])
            smallest++;

        if (heap[i] > heap[smallest])
        {
            swap(heap[i], heap[smallest]);
            i = smallest;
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
    cout << "Min Heap elements: ";
    for (int i = 1; i <= n; i++)
        cout << heap[i] << " ";
    cout << endl;
}

void findMin()
{
    if (n == 0)
        cout << "Heap is empty!\n";
    else
        cout << "Minimum element (Root): " << heap[1] << endl;
}

void findMax()
{
    if (n == 0)
    {
        cout << "Heap is empty!\n";
        return;
    }
    int mx = heap[1];
    for (int i = n / 2 + 1; i <= n; i++)
    {
        if (heap[i] > mx)
            mx = heap[i];
    }
    cout << "Maximum element: " << mx << endl;
}

int main()
{
    int choice, val;
    do
    {
        cout << "\n=== Min Heap Menu ===";
        cout << "\n1. Insert Element";
        cout << "\n2. Delete Root Element";
        cout << "\n3. Display Heap Elements";
        cout << "\n4. Find Minimum Element";
        cout << "\n5. Find Maximum Element";
        cout << "\n6. Exit";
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
            findMin();
            break;
        case 5:
            findMax();
            break;
        case 6:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 6);

    return 0;
}
