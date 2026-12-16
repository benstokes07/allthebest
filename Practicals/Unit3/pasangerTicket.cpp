// Write a program that maintains a queue of passengers waiting to see a ticket agent. 
// The program user should be able to insert a new passenger at the rear of the queue, 
// Display the passenger at the front of the Queue, or remove the passenger at the front of the queue. 
// The program will display the number of passengers left in the queue just before it terminates.


#include <iostream>
using namespace std;

#define SIZE 100

string q[SIZE];
int front = -1, rear = -1;

void insertPassenger()
{
    string name;

    if (rear == SIZE - 1)
    {
        cout << "Queue is Full!\n";
        return;
    }

    cout << "Enter Passenger Name: ";
    cin >> name;

    if (front == -1)
        front = 0;

    rear++;
    q[rear] = name;

    cout << "Passenger Added Successfully!\n";
}

void displayFront()
{
    if (front == -1)
    {
        cout << "Queue is Empty!\n";
        return;
    }

    cout << "First Passenger: " << q[front] << endl;
}

void removePassenger()
{
    if (front == -1)
    {
        cout << "Queue is Empty!\n";
        return;
    }

    cout << "Removed Passenger: " << q[front] << endl;

    if (front == rear)
        front = rear = -1;
    else
        front++;
}

int countPassengers()
{
    if (front == -1)
        return 0;

    return rear - front + 1;
}

int main()
{
    int choice;

    do
    {
        cout << "\n1. Insert Passenger";
        cout << "\n2. Display Front Passenger";
        cout << "\n3. Remove Passenger";
        cout << "\n4. Exit";
        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1: insertPassenger(); break;
            case 2: displayFront(); break;
            case 3: removePassenger(); break;
            case 4:
                cout << "Passengers Left: "
                     << countPassengers() << endl;
                cout << "Program Terminated!";
                break;
            default: cout << "Invalid Choice!";
        }

    } while (choice != 4);

    return 0;
}
