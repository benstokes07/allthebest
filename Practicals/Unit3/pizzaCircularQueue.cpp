// Pizza parlour accepting maximum n orders. Orders are served on an FCFS basis. 
// Order once placed can’t be cancelled. Write C++ program to simulate 
// the system using circular QUEUE.


#include <iostream>
using namespace std;

#define SIZE 5

int q[SIZE];
int front = -1, rear = -1;

void placeOrder()
{
    int order;

    if ((rear + 1) % SIZE == front)
    {
        cout << "Queue is Full! Cannot accept order.\n";
        return;
    }

    cout << "Enter Order Number: ";
    cin >> order;

    if (front == -1)
        front = 0;

    rear = (rear + 1) % SIZE;
    q[rear] = order;

    cout << "Order Placed Successfully!\n";
}

void serveOrder()
{
    if (front == -1)
    {
        cout << "No Orders to Serve!\n";
        return;
    }

    cout << "Order Served: " << q[front] << endl;

    if (front == rear)
        front = rear = -1;
    else
        front = (front + 1) % SIZE;
}

void display()
{
    if (front == -1)
    {
        cout << "No Pending Orders!\n";
        return;
    }

    cout << "Pending Orders: ";

    int i = front;

    while (true)
    {
        cout << q[i] << " ";
        if (i == rear)
            break;

        i = (i + 1) % SIZE;
    }

    cout << endl;
}

int main()
{
    int choice;

    do
    {
        cout << "\n1. Place Order";
        cout << "\n2. Serve Order";
        cout << "\n3. Display Orders";
        cout << "\n4. Exit";
        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1: placeOrder(); break;
            case 2: serveOrder(); break;
            case 3: display(); break;
            case 4: cout << "Thank You!"; break;
            default: cout << "Invalid Choice!";
        }

    } while (choice != 4);

    return 0;
}
