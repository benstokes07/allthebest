// In the Second Year Computer Engineering class, there are two groups of students based on their favorite sports:
// ●	Set A includes students who like Cricket.
// ●	Set B includes students who like Football.
// Write a C++ program to represent these two sets using linked lists and perform the following operations:
// a) Find and display the set of students who like both Cricket and Football.
// b) Find and display the set of students who like either Cricket or Football, but not both.
// c) Display the number of students who like neither Cricket nor Football.

#include <iostream>
using namespace std;

struct Node
{
    int roll;
    Node *next;
};

// Insert student into linked list
void insert(Node *&head, int r)
{
    Node *newNode = new Node;
    newNode->roll = r;
    newNode->next = head;
    head = newNode;
}

// Check whether student exists in a set
bool search(Node *head, int r)
{
    while (head != NULL)
    {
        if (head->roll == r)
            return true;

        head = head->next;
    }

    return false;
}

// Display students
void display(Node *head)
{
    if (head == NULL)
    {
        cout << "No students";
        return;
    }

    while (head != NULL)
    {
        cout << head->roll << " ";
        head = head->next;
    }
    cout << endl;
}

int main()
{
    Node *A = NULL;
    Node *B = NULL;

    int n, r, total;

    cout << "Enter total number of students: ";
    cin >> total;

    // Cricket set
    cout << "\nEnter number of Cricket lovers: ";
    cin >> n;

    cout << "Enter roll numbers:\n";
    for (int i = 0; i < n; i++)
    {
        cin >> r;
        if (!search(A, r))
            insert(A, r);
    }

    // Football set
    cout << "\nEnter number of Football lovers: ";
    cin >> n;

    cout << "Enter roll numbers:\n";
    for (int i = 0; i < n; i++)
    {
        cin >> r;
        if (!search(B, r))
            insert(B, r);
    }

    // A. Intersection
    cout << "\nStudents who like BOTH Cricket and Football:\n";

    Node *temp = A;
    while (temp != NULL)
    {
        if (search(B, temp->roll))
            cout << temp->roll << " ";

        temp = temp->next;
    }

    // B. Symmetric Difference
    cout << "\n\nStudents who like EITHER sport but NOT both:\n";

    temp = A;
    while (temp != NULL)
    {
        if (!search(B, temp->roll))
            cout << temp->roll << " ";

        temp = temp->next;
    }

    temp = B;
    while (temp != NULL)
    {
        if (!search(A, temp->roll))
            cout << temp->roll << " ";

        temp = temp->next;
    }

    // C. Neither
    int neither = 0;

    for (int i = 1; i <= total; i++)
    {
        if (!search(A, i) && !search(B, i))
            neither++;
    }

    cout << "\n\nNumber of students who like NEITHER sport: "
         << neither << endl;

    return 0;
}
