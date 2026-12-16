// Assignment 3 - Problem 5
// Write a program that maintains a queue of passengers waiting to see a ticket agent.
// Operations: insert new passenger at rear, display passenger at front, remove
// passenger at front. Display the number of passengers left in the queue before terminating.
//
// Time Complexity:
//   - Enqueue (push), Dequeue (pop), Front, Size: O(1) each
// Space Complexity: O(n) for storing n passengers in the queue

#include <iostream>
#include <queue>
#include <string>
using namespace std;

int main()
{
    queue<string> passengers;
    int choice;
    string name;

    do
    {
        cout << "\n=== Ticket Agent Passenger Queue ===";
        cout << "\n1. Add Passenger to Rear";
        cout << "\n2. Display Front Passenger";
        cout << "\n3. Serve (Remove) Front Passenger";
        cout << "\n4. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter passenger name: ";
            cin >> name;
            passengers.push(name);
            cout << name << " joined the queue.\n";
            break;
        case 2:
            if (passengers.empty())
                cout << "Queue is empty!\n";
            else
                cout << "Front Passenger: " << passengers.front() << endl;
            break;
        case 3:
            if (passengers.empty())
                cout << "Queue is empty!\n";
            else
            {
                cout << "Serving and removing: " << passengers.front() << endl;
                passengers.pop();
            }
            break;
        case 4:
            cout << "\nPassengers left in queue: " << passengers.size() << endl;
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 4);

    return 0;
}
