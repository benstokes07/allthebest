// Assignment 2 - Problem 1
// Ticket reservation system for Galaxy Multiplex (8 rows, 8 seats per row).
// Doubly circular linked list tracks availability of seats in each row.
// An array stores head pointers for each row's linked list.
// Initially some seats are randomly booked.
// Operations: Display available seats, Book one or more seats, Cancel booking.
//
// Time Complexity:
//   - Initialize seats: O(R * S) = O(64) = O(1), where R=8 rows, S=8 seats
//   - Display available seats: O(R * S) = O(1)
//   - Book / Cancel seat: O(S) per seat = O(1)
// Space Complexity: O(R * S) = O(1) for doubly circular linked list nodes and head array

#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

struct SeatNode
{
    int seatNo;
    bool booked;
    SeatNode *next;
    SeatNode *prev;
};

SeatNode *head[8];

void initializeSeats()
{
    srand(time(0));
    for (int i = 0; i < 8; i++)
    {
        head[i] = NULL;
        for (int j = 1; j <= 8; j++)
        {
            SeatNode *newNode = new SeatNode;
            newNode->seatNo = j;
            newNode->booked = (rand() % 4 == 0); // Randomly pre-book ~25% seats

            if (head[i] == NULL)
            {
                head[i] = newNode;
                newNode->next = newNode;
                newNode->prev = newNode;
            }
            else
            {
                SeatNode *last = head[i]->prev;
                newNode->next = head[i];
                newNode->prev = last;
                last->next = newNode;
                head[i]->prev = newNode;
            }
        }
    }
}

void displayAvailableSeats()
{
    cout << "\n--- Available Seats (Galaxy Multiplex) ---\n";
    for (int i = 0; i < 8; i++)
    {
        cout << "Row " << i + 1 << ": ";
        SeatNode *temp = head[i];
        bool anyAvailable = false;
        do
        {
            if (!temp->booked)
            {
                cout << "S" << temp->seatNo << " ";
                anyAvailable = true;
            }
            else
            {
                cout << "[X] ";
            }
            temp = temp->next;
        } while (temp != head[i]);

        if (!anyAvailable)
            cout << "(Full)";
        cout << endl;
    }
}

void bookSeats()
{
    int row, count, seat;
    cout << "Enter row number (1-8): ";
    cin >> row;
    if (row < 1 || row > 8)
    {
        cout << "Invalid row number!\n";
        return;
    }

    cout << "How many seats to book? ";
    cin >> count;

    for (int k = 0; k < count; k++)
    {
        cout << "Enter seat number (1-8): ";
        cin >> seat;
        if (seat < 1 || seat > 8)
        {
            cout << "Invalid seat number!\n";
            continue;
        }

        SeatNode *temp = head[row - 1];
        do
        {
            if (temp->seatNo == seat)
            {
                if (!temp->booked)
                {
                    temp->booked = true;
                    cout << "Row " << row << " Seat " << seat << " booked successfully!\n";
                }
                else
                {
                    cout << "Row " << row << " Seat " << seat << " is already booked!\n";
                }
                break;
            }
            temp = temp->next;
        } while (temp != head[row - 1]);
    }
}

void cancelBooking()
{
    int row, seat;
    cout << "Enter row number (1-8): ";
    cin >> row;
    cout << "Enter seat number (1-8): ";
    cin >> seat;

    if (row < 1 || row > 8 || seat < 1 || seat > 8)
    {
        cout << "Invalid row or seat number!\n";
        return;
    }

    SeatNode *temp = head[row - 1];
    do
    {
        if (temp->seatNo == seat)
        {
            if (temp->booked)
            {
                temp->booked = false;
                cout << "Booking cancelled for Row " << row << " Seat " << seat << ".\n";
            }
            else
            {
                cout << "Seat is not currently booked!\n";
            }
            return;
        }
        temp = temp->next;
    } while (temp != head[row - 1]);
}

int main()
{
    initializeSeats();
    int choice;

    do
    {
        cout << "\n=== Galaxy Multiplex Ticket System ===";
        cout << "\n1. Display Available Seats";
        cout << "\n2. Book Seat(s)";
        cout << "\n3. Cancel Booking";
        cout << "\n4. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            displayAvailableSeats();
            break;
        case 2:
            bookSeats();
            break;
        case 3:
            cancelBooking();
            break;
        case 4:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 4);

    return 0;
}
