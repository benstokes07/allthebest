// Assignment 2 - Problem 2
// Develop a C++ program to store and manage an appointment schedule for a single day
// using a linked list. Define start time, end time, and min/max duration.
// Operations:
// a) Display currently available time slots
// b) Book a new appointment within defined time limits
// c) Cancel an existing appointment after validating time, availability, and correctness
// d) Sort appointment list in order of appointment times
// e) Sort list based on appointment times using pointer manipulation (without swapping data)
//
// Time Complexity:
//   - Book appointment: O(n) for overlap check, O(1) for insertion
//   - Cancel appointment: O(n)
//   - Display available slots: O(n^2) due to sorting + O(n) scan
//   - Sort (by data or pointer manipulation): O(n^2), where n is number of appointments
// Space Complexity: O(n) for storing n appointment nodes in the linked list

#include <iostream>
#include <string>
using namespace std;

struct Appointment
{
    int startTime; // in minutes from midnight (e.g., 540 = 09:00)
    int endTime;
    string patientName;
    Appointment *next;
};

Appointment *head = NULL;
const int DAY_START = 9 * 60;  // 09:00 AM (540)
const int DAY_END = 17 * 60;   // 05:00 PM (1020)
const int MIN_DUR = 15;        // 15 minutes
const int MAX_DUR = 120;       // 2 hours

void printTime(int mins)
{
    int h = mins / 60;
    int m = mins % 60;
    if (h < 10) cout << "0";
    cout << h << ":";
    if (m < 10) cout << "0";
    cout << m;
}

int toMinutes(int hh, int mm)
{
    return hh * 60 + mm;
}

bool isOverlapping(int s, int e)
{
    Appointment *temp = head;
    while (temp != NULL)
    {
        if (s < temp->endTime && e > temp->startTime)
            return true;
        temp = temp->next;
    }
    return false;
}

// Sort using pointer manipulation (without swapping data values)
void sortByPointerManipulation()
{
    if (head == NULL || head->next == NULL)
        return;

    Appointment *sorted = NULL;
    Appointment *curr = head;

    while (curr != NULL)
    {
        Appointment *nextNode = curr->next;
        if (sorted == NULL || curr->startTime < sorted->startTime)
        {
            curr->next = sorted;
            sorted = curr;
        }
        else
        {
            Appointment *p = sorted;
            while (p->next != NULL && p->next->startTime <= curr->startTime)
                p = p->next;
            curr->next = p->next;
            p->next = curr;
        }
        curr = nextNode;
    }
    head = sorted;
}

// Standard sort by swapping data values
void sortByData()
{
    if (head == NULL)
        return;

    for (Appointment *i = head; i != NULL; i = i->next)
    {
        for (Appointment *j = i->next; j != NULL; j = j->next)
        {
            if (i->startTime > j->startTime)
            {
                swap(i->startTime, j->startTime);
                swap(i->endTime, j->endTime);
                swap(i->patientName, j->patientName);
            }
        }
    }
}

void displayBooked()
{
    if (head == NULL)
    {
        cout << "\nNo appointments booked yet.\n";
        return;
    }
    cout << "\n--- Booked Appointments ---\n";
    Appointment *temp = head;
    while (temp != NULL)
    {
        printTime(temp->startTime);
        cout << " - ";
        printTime(temp->endTime);
        cout << " | " << temp->patientName << endl;
        temp = temp->next;
    }
}

void displayAvailableSlots()
{
    sortByPointerManipulation();
    cout << "\n--- Available Time Slots ---\n";
    int current = DAY_START;
    Appointment *temp = head;
    bool found = false;

    while (temp != NULL)
    {
        if (temp->startTime - current >= MIN_DUR)
        {
            printTime(current);
            cout << " - ";
            printTime(temp->startTime);
            cout << endl;
            found = true;
        }
        if (temp->endTime > current)
            current = temp->endTime;
        temp = temp->next;
    }

    if (DAY_END - current >= MIN_DUR)
    {
        printTime(current);
        cout << " - ";
        printTime(DAY_END);
        cout << endl;
        found = true;
    }

    if (!found)
        cout << "No available slots remaining.\n";
}

void bookAppointment()
{
    int sh, sm, eh, em;
    string name;

    cout << "Enter start time (HH MM in 24-hr format): ";
    cin >> sh >> sm;
    cout << "Enter end time (HH MM in 24-hr format): ";
    cin >> eh >> em;

    int s = toMinutes(sh, sm);
    int e = toMinutes(eh, em);
    int dur = e - s;

    if (s < DAY_START || e > DAY_END || s >= e)
    {
        cout << "Invalid time! Schedule hours are 09:00 to 17:00.\n";
        return;
    }
    if (dur < MIN_DUR || dur > MAX_DUR)
    {
        cout << "Duration must be between " << MIN_DUR << " and " << MAX_DUR << " minutes.\n";
        return;
    }
    if (isOverlapping(s, e))
    {
        cout << "Slot overlaps with an existing appointment!\n";
        return;
    }

    cout << "Enter patient name: ";
    cin >> name;

    Appointment *newNode = new Appointment{s, e, name, head};
    head = newNode; // Inserted randomly at head
    cout << "Appointment booked successfully!\n";
}

void cancelAppointment()
{
    int sh, sm, eh, em;
    cout << "Enter start time of appointment to cancel (HH MM): ";
    cin >> sh >> sm;
    cout << "Enter end time of appointment to cancel (HH MM): ";
    cin >> eh >> em;

    int s = toMinutes(sh, sm);
    int e = toMinutes(eh, em);

    if (s < DAY_START || e > DAY_END || s >= e)
    {
        cout << "Invalid time range!\n";
        return;
    }

    Appointment *temp = head, *prev = NULL;
    while (temp != NULL)
    {
        if (temp->startTime == s && temp->endTime == e)
        {
            if (prev == NULL)
                head = temp->next;
            else
                prev->next = temp->next;

            cout << "Cancelled appointment for " << temp->patientName << ".\n";
            delete temp;
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    cout << "No matching appointment found!\n";
}

int main()
{
    int choice;
    do
    {
        cout << "\n=== Daily Appointment Scheduler (09:00 - 17:00) ===";
        cout << "\n1. Display Available Time Slots";
        cout << "\n2. Book New Appointment";
        cout << "\n3. Cancel Appointment";
        cout << "\n4. Sort Appointments (by Data)";
        cout << "\n5. Sort Appointments (Pointer Manipulation)";
        cout << "\n6. Display Booked Appointments";
        cout << "\n7. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            displayAvailableSlots();
            break;
        case 2:
            bookAppointment();
            break;
        case 3:
            cancelAppointment();
            break;
        case 4:
            sortByData();
            cout << "Sorted by data.\n";
            displayBooked();
            break;
        case 5:
            sortByPointerManipulation();
            cout << "Sorted using pointer manipulation.\n";
            displayBooked();
            break;
        case 6:
            displayBooked();
            break;
        case 7:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 7);

    return 0;
}
