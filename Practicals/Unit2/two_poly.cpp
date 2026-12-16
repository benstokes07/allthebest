// WAP to perform addition of two polynomials using singly linked list.

#include <iostream>
using namespace std;

struct Node
{
    int coeff, exp;
    Node *next;
};

// Insert a term into polynomial
void insert(Node *&head, int c, int e)
{
    Node *newNode = new Node;
    newNode->coeff = c;
    newNode->exp = e;
    newNode->next = NULL;

    if (head == NULL)
        head = newNode;
    else
    {
        Node *temp = head;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
    }
}

// Display polynomial
void display(Node *head)
{
    while (head != NULL)
    {
        cout << head->coeff << "x^" << head->exp;

        if (head->next != NULL)
            cout << " + ";

        head = head->next;
    }
    cout << endl;
}

// Add two polynomials
Node* add(Node *p1, Node *p2)
{
    Node *result = NULL;

    while (p1 != NULL && p2 != NULL)
    {
        if (p1->exp == p2->exp)
        {
            int sum = p1->coeff + p2->coeff;

            if (sum != 0)
                insert(result, sum, p1->exp);

            p1 = p1->next;
            p2 = p2->next;
        }
        else if (p1->exp > p2->exp)
        {
            insert(result, p1->coeff, p1->exp);
            p1 = p1->next;
        }
        else
        {
            insert(result, p2->coeff, p2->exp);
            p2 = p2->next;
        }
    }

    // Copy remaining terms of first polynomial
    while (p1 != NULL)
    {
        insert(result, p1->coeff, p1->exp);
        p1 = p1->next;
    }

    // Copy remaining terms of second polynomial
    while (p2 != NULL)
    {
        insert(result, p2->coeff, p2->exp);
        p2 = p2->next;
    }

    return result;
}

int main()
{
    Node *p1 = NULL, *p2 = NULL, *result = NULL;
    int n, c, e;

    cout << "Enter number of terms in first polynomial: ";
    cin >> n;

    cout << "Enter coefficient and exponent in descending order:\n";

    for (int i = 0; i < n; i++)
    {
        cin >> c >> e;
        insert(p1, c, e);
    }

    cout << "\nEnter number of terms in second polynomial: ";
    cin >> n;

    cout << "Enter coefficient and exponent in descending order:\n";

    for (int i = 0; i < n; i++)
    {
        cin >> c >> e;
        insert(p2, c, e);
    }

    cout << "\nFirst Polynomial: ";
    display(p1);

    cout << "Second Polynomial: ";
    display(p2);

    result = add(p1, p2);

    cout << "Addition Result: ";
    display(result);

    return 0;
}
