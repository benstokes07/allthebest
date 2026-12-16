// Develop a menu-driven C++ program to implement a Max Heap using an array.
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

    while (i > 1 && heap[i] > heap[i / 2])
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
        int largest = 2 * i;

        if (largest + 1 <= n &&
            heap[largest + 1] > heap[largest])
        {
            largest++;
        }

        if (heap[i] < heap[largest])
        {
            swap(heap[i], heap[largest]);
            i = largest;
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

// Find maximum element
void findMax()
{
    if (n == 0)
        cout << "Heap is Empty!\n";
    else
        cout << "Maximum Element: " << heap[1] << endl;
}

int main()
{
    int choice, value;

    do
    {
        cout << "\n1. Insert Element";
        cout << "\n2. Delete Root";
        cout << "\n3. Display Heap";
        cout << "\n4. Find Maximum";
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
                findMax();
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

