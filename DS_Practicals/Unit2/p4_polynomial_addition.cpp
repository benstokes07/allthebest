// Assignment 2 - Problem 4
// WAP to perform addition of two polynomials using singly linked list.
//
// Time Complexity:
//   - Insert term in sorted order: O(n)
//   - Add two polynomials: O(n + m), where n and m are terms in poly1 and poly2
// Space Complexity: O(n + m) for storing the resultant polynomial linked list

#include <iostream>
using namespace std;

struct Term
{
    int coeff;
    int exp;
    Term *next;
};

void insertTerm(Term *&head, int c, int e)
{
    if (c == 0)
        return;

    Term *newNode = new Term{c, e, NULL};

    if (head == NULL || head->exp < e)
    {
        newNode->next = head;
        head = newNode;
        return;
    }

    Term *temp = head;
    Term *prev = NULL;
    while (temp != NULL && temp->exp > e)
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp != NULL && temp->exp == e)
    {
        temp->coeff += c;
        delete newNode;
    }
    else
    {
        newNode->next = temp;
        if (prev != NULL)
            prev->next = newNode;
    }
}

Term *addPolynomials(Term *p1, Term *p2)
{
    Term *res = NULL;
    while (p1 != NULL && p2 != NULL)
    {
        if (p1->exp > p2->exp)
        {
            insertTerm(res, p1->coeff, p1->exp);
            p1 = p1->next;
        }
        else if (p2->exp > p1->exp)
        {
            insertTerm(res, p2->coeff, p2->exp);
            p2 = p2->next;
        }
        else
        {
            insertTerm(res, p1->coeff + p2->coeff, p1->exp);
            p1 = p1->next;
            p2 = p2->next;
        }
    }
    while (p1 != NULL)
    {
        insertTerm(res, p1->coeff, p1->exp);
        p1 = p1->next;
    }
    while (p2 != NULL)
    {
        insertTerm(res, p2->coeff, p2->exp);
        p2 = p2->next;
    }
    return res;
}

void displayPolynomial(Term *head)
{
    if (head == NULL)
    {
        cout << "0\n";
        return;
    }
    Term *temp = head;
    while (temp != NULL)
    {
        cout << temp->coeff << "x^" << temp->exp;
        if (temp->next != NULL)
            cout << " + ";
        temp = temp->next;
    }
    cout << endl;
}

int main()
{
    Term *poly1 = NULL, *poly2 = NULL;
    int n1, n2, c, e;

    cout << "Enter number of terms in Polynomial 1: ";
    cin >> n1;
    cout << "Enter coeff and exponent for each term:\n";
    for (int i = 0; i < n1; i++)
    {
        cin >> c >> e;
        insertTerm(poly1, c, e);
    }

    cout << "Enter number of terms in Polynomial 2: ";
    cin >> n2;
    cout << "Enter coeff and exponent for each term:\n";
    for (int i = 0; i < n2; i++)
    {
        cin >> c >> e;
        insertTerm(poly2, c, e);
    }

    cout << "\nPolynomial 1: ";
    displayPolynomial(poly1);

    cout << "Polynomial 2: ";
    displayPolynomial(poly2);

    Term *sum = addPolynomials(poly1, poly2);
    cout << "Sum: ";
    displayPolynomial(sum);

    return 0;
}
