// Develop a menu-driven C++ program to implement a Min Heap using an array.
// The program should support the following operations:
// ●	Insert an element
// ●	Delete the root element
// ●	Display heap elements
// ●	Find the maximum element


#include <iostream>
using namespace std;

int heap[100];
int n = 0;

// Insert element
void insert(int value)
{
    n++;
    int i = n;

    heap[i] = value;

    while (i > 1 && heap[i] < heap[i / 2])
    {
        swap(heap[i], heap[i / 2]);
        i = i / 2;
    }

    cout << "Element Inserted!\n";
}

// Delete root element
void deleteRoot()
{
    if (n == 0)
    {
        cout << "Heap is Empty!\n";
        return;
    }

    cout << "Deleted Element: " << heap[1] << endl;

    heap[1] = heap[n];
    n--;

    int i = 1;

    while (2 * i <= n)
    {
        int smallest = 2 * i;

        if (smallest + 1 <= n &&
            heap[smallest + 1] < heap[smallest])
        {
            smallest++;
        }

        if (heap[i] > heap[smallest])
        {
            swap(heap[i], heap[smallest]);
            i = smallest;
        }
        else
            break;
    }
}

// Display heap
void display()
{
    if (n == 0)
    {
        cout << "Heap is Empty!\n";
        return;
    }

    cout << "Heap Elements: ";

    for (int i = 1; i <= n; i++)
        cout << heap[i] << " ";

    cout << endl;
}

// Find minimum element
void findMin()
{
    if (n == 0)
        cout << "Heap is Empty!\n";
    else
        cout << "Minimum Element: " << heap[1] << endl;
}

int main()
{
    int choice, value;

    do
    {
        cout << "\n1. Insert Element";
        cout << "\n2. Delete Root";
        cout << "\n3. Display Heap";
        cout << "\n4. Find Minimum";
        cout << "\n5. Exit";

        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                if (n == 99)
                    cout << "Heap is Full!\n";
                else
                {
                    cout << "Enter value: ";
                    cin >> value;
                    insert(value);
                }
                break;

            case 2:
                deleteRoot();
                break;

            case 3:
                display();
                break;

            case 4:
                findMin();
                break;

            case 5:
                cout << "Program Terminated!";
                break;

            default:
                cout << "Invalid Choice!";
        }

    } while (choice != 5);

    return 0;
}
