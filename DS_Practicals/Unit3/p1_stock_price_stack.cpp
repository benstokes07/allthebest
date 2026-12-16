// Assignment 3 - Problem 1
// WAP to build a simple stock price tracker that keeps a history of daily stock
// prices entered by the user. Implement a stack using a linked list to store these
// integer prices.
// Operations: record(price), remove(), latest(), isEmpty()
//
// Time Complexity:
//   - record(price), remove(), latest(), isEmpty(): O(1) each
// Space Complexity: O(n) for storing n stock prices in the linked-list stack

#include <iostream>
using namespace std;

struct Node
{
    int price;
    Node *next;
};

class StockStack
{
    Node *top;

public:
    StockStack() { top = NULL; }

    bool isEmpty()
    {
        return (top == NULL);
    }

    void record(int price)
    {
        Node *newNode = new Node{price, top};
        top = newNode;
        cout << "Recorded stock price: " << price << endl;
    }

    int remove()
    {
        if (isEmpty())
        {
            cout << "No prices recorded (Stack Underflow)!\n";
            return -1;
        }
        Node *temp = top;
        int val = temp->price;
        top = top->next;
        delete temp;
        return val;
    }

    int latest()
    {
        if (isEmpty())
        {
            cout << "No prices recorded!\n";
            return -1;
        }
        return top->price;
    }
};

int main()
{
    StockStack tracker;
    int choice, price;

    do
    {
        cout << "\n=== Stock Price Tracker ===";
        cout << "\n1. record(price) - Add new price";
        cout << "\n2. remove() - Remove & return most recent price";
        cout << "\n3. latest() - View most recent price";
        cout << "\n4. isEmpty() - Check if empty";
        cout << "\n5. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter stock price: ";
            cin >> price;
            tracker.record(price);
            break;
        case 2:
        {
            int removed = tracker.remove();
            if (removed != -1)
                cout << "Removed price: " << removed << endl;
            break;
        }
        case 3:
        {
            int topPrice = tracker.latest();
            if (topPrice != -1)
                cout << "Latest price: " << topPrice << endl;
            break;
        }
        case 4:
            if (tracker.isEmpty())
                cout << "Stock history is empty.\n";
            else
                cout << "Stock history is NOT empty.\n";
            break;
        case 5:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 5);

    return 0;
}
