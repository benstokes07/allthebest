// Assignment 3 - Problem 4
// Pizza parlour accepting maximum n orders. Orders are served on an FCFS basis.
// Order once placed can't be cancelled. Write C++ program to simulate the system
// using circular QUEUE.
//
// Time Complexity:
//   - placeOrder(), serveOrder(), isFull(), isEmpty(): O(1)
//   - displayOrders(): O(n), where n is current number of pending orders
// Space Complexity: O(capacity) for the circular queue array

#include <iostream>
using namespace std;

class PizzaQueue
{
    int *orders;
    int front, rear, capacity, count;

public:
    PizzaQueue(int n)
    {
        capacity = n;
        orders = new int[capacity];
        front = 0;
        rear = -1;
        count = 0;
    }

    ~PizzaQueue()
    {
        delete[] orders;
    }

    bool isFull() { return count == capacity; }
    bool isEmpty() { return count == 0; }

    void placeOrder(int orderId)
    {
        if (isFull())
        {
            cout << "Order Queue Full! Cannot accept more orders.\n";
            return;
        }
        rear = (rear + 1) % capacity;
        orders[rear] = orderId;
        count++;
        cout << "Order #" << orderId << " placed successfully.\n";
    }

    void serveOrder()
    {
        if (isEmpty())
        {
            cout << "No pending orders to serve!\n";
            return;
        }
        cout << "Serving Order #" << orders[front] << " (FCFS).\n";
        front = (front + 1) % capacity;
        count--;
    }

    void displayOrders()
    {
        if (isEmpty())
        {
            cout << "No pending orders.\n";
            return;
        }
        cout << "Pending Orders: ";
        for (int i = 0; i < count; i++)
        {
            int idx = (front + i) % capacity;
            cout << "#" << orders[idx] << " ";
        }
        cout << endl;
    }
};

int main()
{
    int n, choice, orderId = 101;
    cout << "Enter maximum number of orders pizza parlour can accept (n): ";
    cin >> n;

    PizzaQueue pq(n);

    do
    {
        cout << "\n=== Pizza Parlour (Circular Queue) ===";
        cout << "\n1. Place Order";
        cout << "\n2. Serve Order";
        cout << "\n3. Display Pending Orders";
        cout << "\n4. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            pq.placeOrder(orderId++);
            break;
        case 2:
            pq.serveOrder();
            break;
        case 3:
            pq.displayOrders();
            break;
        case 4:
            cout << "Closing Pizza Parlour...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 4);

    return 0;
}
