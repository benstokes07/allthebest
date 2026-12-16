// Assignment 2 - Problem 3
// Second Year Computer Engineering class has two groups of students:
// Set A: students who like Cricket
// Set B: students who like Football
// Represent these two sets using linked lists and perform:
// a) Students who like both Cricket and Football
// b) Students who like either Cricket or Football, but not both
// c) Number of students who like neither Cricket nor Football
//
// Time Complexity:
//   - Insert unique roll: O(n)
//   - Intersection / Symmetric Difference / Union: O(|A| * |B|)
// Space Complexity: O(|A| + |B|) for linked list nodes of sets and results

#include <iostream>
using namespace std;

struct Node
{
    int roll;
    Node *next;
};

void insert(Node *&head, int roll)
{
    Node *temp = head;
    while (temp != NULL)
    {
        if (temp->roll == roll)
            return; // Avoid duplicates
        temp = temp->next;
    }
    Node *newNode = new Node{roll, head};
    head = newNode;
}

bool contains(Node *head, int roll)
{
    while (head != NULL)
    {
        if (head->roll == roll)
            return true;
        head = head->next;
    }
    return false;
}

void display(Node *head)
{
    if (head == NULL)
    {
        cout << "Empty";
        return;
    }
    while (head != NULL)
    {
        cout << head->roll << " ";
        head = head->next;
    }
}

int main()
{
    int totalStudents, nA, nB, r;
    Node *setA = NULL, *setB = NULL;

    cout << "Enter total number of students in SY Computer class: ";
    cin >> totalStudents;

    cout << "Enter number of students who like Cricket (Set A): ";
    cin >> nA;
    cout << "Enter roll numbers for Set A:\n";
    for (int i = 0; i < nA; i++)
    {
        cin >> r;
        insert(setA, r);
    }

    cout << "Enter number of students who like Football (Set B): ";
    cin >> nB;
    cout << "Enter roll numbers for Set B:\n";
    for (int i = 0; i < nB; i++)
    {
        cin >> r;
        insert(setB, r);
    }

    // a) Both Cricket and Football (Intersection)
    Node *both = NULL;
    for (Node *p = setA; p != NULL; p = p->next)
    {
        if (contains(setB, p->roll))
            insert(both, p->roll);
    }
    cout << "\na) Students who like both Cricket and Football: ";
    display(both);

    // b) Either Cricket or Football, but not both (Symmetric Difference)
    Node *eitherNotBoth = NULL;
    for (Node *p = setA; p != NULL; p = p->next)
    {
        if (!contains(setB, p->roll))
            insert(eitherNotBoth, p->roll);
    }
    for (Node *p = setB; p != NULL; p = p->next)
    {
        if (!contains(setA, p->roll))
            insert(eitherNotBoth, p->roll);
    }
    cout << "\nb) Students who like either Cricket or Football, but not both: ";
    display(eitherNotBoth);

    // c) Neither Cricket nor Football
    int unionCount = 0;
    Node *unionSet = NULL;
    for (Node *p = setA; p != NULL; p = p->next)
        insert(unionSet, p->roll);
    for (Node *p = setB; p != NULL; p = p->next)
        insert(unionSet, p->roll);
    for (Node *p = unionSet; p != NULL; p = p->next)
        unionCount++;

    int neitherCount = totalStudents - unionCount;
    if (neitherCount < 0)
        neitherCount = 0;
    cout << "\nc) Number of students who like neither Cricket nor Football: " << neitherCount << endl;

    return 0;
}
