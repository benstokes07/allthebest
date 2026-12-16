// The ticket reservation system for Galaxy Multiplex is to be implemented using a C++ program. 
// The multiplex has 8 rows, with 8 seats in each row. 
// A doubly circular linked list will be used to track the availability of seats in each row.
// Initially, assume that some seats are randomly booked. 
// An array will store head pointers for each row’s linked list.
// The system should support the following operations:
// a) Display the current list of available seats.
// b) Book one or more seats as per customer request.
// c) Cancel an existing booking when requested.

#include <iostream>
using namespace std;

struct Node
{
    int seat;
    Node *next, *prev;
};

Node *head[8];

// Create linked lists for all rows
void create()
{
    for (int i = 0; i < 8; i++)
    {
        head[i] = NULL;

        for (int j = 1; j <= 8; j++)
        {
            Node *newNode = new Node;
            newNode->seat = j;

            if (head[i] == NULL)
            {
                head[i] = newNode;
                newNode->next = newNode;
                newNode->prev = newNode;
            }
            else
            {
                Node *last = head[i]->prev;

                newNode->next = head[i];
                newNode->prev = last;
                last->next = newNode;
                head[i]->prev = newNode;
            }
        }
    }
}

// Display available seats
void display()
{
    for (int i = 0; i < 8; i++)
    {
        cout << "\nRow " << i + 1 << ": ";

        if (head[i] == NULL)
        {
            cout << "No seats available";
            continue;
        }

        Node *temp = head[i];

        do
        {
            cout << temp->seat << " ";
            temp = temp->next;
        } while (temp != head[i]);
    }
    cout << endl;
}

// Book a seat
void bookSeat(int row, int seat)
{
    row--;

    if (row < 0 || row >= 8)
    {
        cout << "Invalid row!\n";
        return;
    }

    if (head[row] == NULL)
    {
        cout << "Seat already booked!\n";
        return;
    }

    Node *temp = head[row];

    do
    {
        if (temp->seat == seat)
        {
            // Only one node
            if (temp->next == temp)
                head[row] = NULL;
            else
            {
                temp->prev->next = temp->next;
                temp->next->prev = temp->prev;

                if (temp == head[row])
                    head[row] = temp->next;
            }

            delete temp;
            cout << "Seat booked successfully!\n";
            return;
        }

        temp = temp->next;

    } while (temp != head[row]);

    cout << "Seat is already booked or invalid!\n";
}

// Cancel a booking
void cancelSeat(int row, int seat)
{
    row--;

    if (row < 0 || row >= 8 || seat < 1 || seat > 8)
    {
        cout << "Invalid row or seat!\n";
        return;
    }

    Node *newNode = new Node;
    newNode->seat = seat;

    if (head[row] == NULL)
    {
        head[row] = newNode;
        newNode->next = newNode;
        newNode->prev = newNode;
    }
    else
    {
        Node *temp = head[row];

        do
        {
            if (temp->seat == seat)
            {
                cout << "This seat is already available!\n";
                delete newNode;
                return;
            }
            temp = temp->next;
        } while (temp != head[row]);

        Node *last = head[row]->prev;

        newNode->next = head[row];
        newNode->prev = last;
        last->next = newNode;
        head[row]->prev = newNode;
    }

    cout << "Booking cancelled successfully!\n";
}

int main()
{
    int choice, row, seat;

    create();

    // Initially booked seats
    bookSeat(1, 2);
    bookSeat(2, 4);
    bookSeat(3, 5);
    bookSeat(4, 1);

    do
    {
        cout << "\n\n===== GALAXY MULTIPLEX =====";
        cout << "\n1. Display Available Seats";
        cout << "\n2. Book Seat";
        cout << "\n3. Cancel Booking";
        cout << "\n4. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                display();
                break;

            case 2:
                cout << "Enter row number (1-8): ";
                cin >> row;
                cout << "Enter seat number (1-8): ";
                cin >> seat;
                bookSeat(row, seat);
                break;

            case 3:
                cout << "Enter row number (1-8): ";
                cin >> row;
                cout << "Enter seat number (1-8): ";
                cin >> seat;
                cancelSeat(row, seat);
                break;

            case 4:
                cout << "Thank you!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 4);

    return 0;
}
