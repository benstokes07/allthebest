// Develop a C++ program to store and manage an appointment schedule for a single day. 
// Appointments should be scheduled randomly using a linked list. 
// The system must define the start time, end time, and specify the minimum and maximum duration 
// allowed for each appointment slot.
// The program should include the following operations:
// a) Display the list of currently available time slots.
//  b) Book a new appointment within the defined time limits.
//  c) Cancel an existing appointment after validating its time, availability, and correctness.
//  d) Sort the appointment list in order of appointment times.
//  e) Sort the list based on appointment times using pointer manipulation (without swapping data values).

#include <iostream>
using namespace std;

struct Node
{
    int start, end;
    Node *next;
};

Node *head = NULL;

const int DAY_START = 9 * 60;
const int DAY_END = 17 * 60;
const int MIN_DURATION = 30;
const int MAX_DURATION = 120;

// Convert time into minutes
int getTime()
{
    int h, m;
    cin >> h >> m;

    if (h < 0 || h > 23 || m < 0 || m > 59)
        return -1;

    return h * 60 + m;
}

// Display time in HH:MM format
void showTime(int t)
{
    cout << (t / 60) << ":";
    if (t % 60 < 10)
        cout << "0";
    cout << (t % 60);
}

// Check whether appointment overlaps
bool isAvailable(int s, int e)
{
    Node *temp = head;

    while (temp != NULL)
    {
        if (s < temp->end && e > temp->start)
            return false;

        temp = temp->next;
    }

    return true;
}

// Add appointment
void bookAppointment()
{
    int s, e;

    cout << "Enter start time (HH MM): ";
    s = getTime();

    cout << "Enter end time (HH MM): ";
    e = getTime();

    int duration = e - s;

    if (s < DAY_START || e > DAY_END || s == -1 || e == -1)
    {
        cout << "Appointment outside working hours!\n";
        return;
    }

    if (duration < MIN_DURATION || duration > MAX_DURATION)
    {
        cout << "Duration must be between 30 and 120 minutes!\n";
        return;
    }

    if (!isAvailable(s, e))
    {
        cout << "Time slot is already booked!\n";
        return;
    }

    Node *newNode = new Node;
    newNode->start = s;
    newNode->end = e;
    newNode->next = head;
    head = newNode;

    cout << "Appointment booked successfully!\n";
}

// Display available time slots
void displayAvailable()
{
    // Sort appointments using pointers
    Node *sorted = NULL;

    while (head != NULL)
    {
        Node *current = head;
        head = head->next;

        if (sorted == NULL || current->start < sorted->start)
        {
            current->next = sorted;
            sorted = current;
        }
        else
        {
            Node *temp = sorted;

            while (temp->next != NULL &&
                   temp->next->start < current->start)
            {
                temp = temp->next;
            }

            current->next = temp->next;
            temp->next = current;
        }
    }

    head = sorted;

    int currentTime = DAY_START;
    Node *temp = head;

    cout << "\nAvailable Time Slots:\n";

    while (temp != NULL)
    {
        if (currentTime < temp->start)
        {
            showTime(currentTime);
            cout << " - ";
            showTime(temp->start);
            cout << endl;
        }

        currentTime = temp->end;
        temp = temp->next;
    }

    if (currentTime < DAY_END)
    {
        showTime(currentTime);
        cout << " - ";
        showTime(DAY_END);
        cout << endl;
    }
}

// Cancel appointment
void cancelAppointment()
{
    int s, e;

    cout << "Enter appointment start time (HH MM): ";
    s = getTime();

    cout << "Enter appointment end time (HH MM): ";
    e = getTime();

    if (s < DAY_START || e > DAY_END ||
        s == -1 || e == -1 || e <= s)
    {
        cout << "Invalid appointment time!\n";
        return;
    }

    Node *temp = head;
    Node *prev = NULL;

    while (temp != NULL)
    {
        if (temp->start == s && temp->end == e)
        {
            if (prev == NULL)
                head = temp->next;
            else
                prev->next = temp->next;

            delete temp;
            cout << "Appointment cancelled successfully!\n";
            return;
        }

        prev = temp;
        temp = temp->next;
    }

    cout << "Appointment not found!\n";
}

// Sort by swapping data values
void sortData()
{
    if (head == NULL)
        return;

    for (Node *i = head; i->next != NULL; i = i->next)
    {
        for (Node *j = head; j->next != NULL; j = j->next)
        {
            if (j->start > j->next->start)
            {
                int tempStart = j->start;
                int tempEnd = j->end;

                j->start = j->next->start;
                j->end = j->next->end;

                j->next->start = tempStart;
                j->next->end = tempEnd;
            }
        }
    }

    cout << "Sorted by swapping data!\n";
}

// Sort using pointer manipulation
void sortPointers()
{
    Node *sorted = NULL;

    while (head != NULL)
    {
        Node *current = head;
        head = head->next;

        if (sorted == NULL || current->start < sorted->start)
        {
            current->next = sorted;
            sorted = current;
        }
        else
        {
            Node *temp = sorted;

            while (temp->next != NULL &&
                   temp->next->start < current->start)
            {
                temp = temp->next;
            }

            current->next = temp->next;
            temp->next = current;
        }
    }

    head = sorted;

    cout << "Sorted using pointer manipulation!\n";
}

// Display all appointments
void displayAppointments()
{
    Node *temp = head;

    cout << "\nBooked Appointments:\n";

    if (temp == NULL)
    {
        cout << "No appointments booked.\n";
        return;
    }

    while (temp != NULL)
    {
        showTime(temp->start);
        cout << " - ";
        showTime(temp->end);
        cout << endl;

        temp = temp->next;
    }
}

int main()
{
    int choice;

    // Initial appointments in unsorted order
    Node *a = new Node{13 * 60, 14 * 60, NULL};
    Node *b = new Node{9 * 60 + 30, 10 * 60 + 30, a};
    Node *c = new Node{11 * 60, 12 * 60, b};

    head = c;

    do
    {
        cout << "\n===== APPOINTMENT SCHEDULER =====";
        cout << "\n1. Display Available Slots";
        cout << "\n2. Book Appointment";
        cout << "\n3. Cancel Appointment";
        cout << "\n4. Sort by Swapping Data";
        cout << "\n5. Sort by Pointer Manipulation";
        cout << "\n6. Display Booked Appointments";
        cout << "\n7. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                displayAvailable();
                break;

            case 2:
                bookAppointment();
                break;

            case 3:
                cancelAppointment();
                break;

            case 4:
                sortData();
                break;

            case 5:
                sortPointers();
                break;

            case 6:
                displayAppointments();
                break;

            case 7:
                cout << "Exiting program...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 7);

    return 0;
}
