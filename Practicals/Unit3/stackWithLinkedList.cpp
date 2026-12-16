// WAP to build a simple stock price tracker that keeps a history of daily 
// stock prices entered by the user. To allow users to go back and view or remove the most 
// recent price, implement a stack using a linked list to store these integer prices.
// Implement the following operations:
// 1.	record(price) – Add a new stock price (an integer) to the stack.
// 2.	remove() – Remove and return the most recent price (top of the stack).
// 3.	latest() – Return the most recent stock price without removing it.
// 4.	isEmpty() – Check if there are no prices recorded.  


#include <iostream> 
using namespace std;

struct Node
{
    int price;
    Node *next;
};

Node *top = NULL;

// Check whether stack is empty
bool isEmpty()
{
    return top == NULL;
}

// Add new stock price
void record(int price)
{
    Node *newNode = new Node;
    newNode->price = price;
    newNode->next = top;
    top = newNode;

    cout << "Stock price recorded!\n";
}

// Remove latest stock price
void remove()
{
    if (isEmpty())
    {
        cout << "No stock prices available!\n";
        return;
    }

    Node *temp = top;

    cout << "Removed price: " << top->price << endl;

    top = top->next;
    delete temp;
}

// Display latest stock price
void latest()
{
    if (isEmpty())
        cout << "No stock prices available!\n";
    else
        cout << "Latest stock price: " << top->price << endl;
}

// Display all stock prices
void display()
{
    Node *temp = top;

    if (isEmpty())
    {
        cout << "Stack is empty!\n";
        return;
    }

    cout << "Stock Price History:\n";

    while (temp != NULL)
    {
        cout << temp->price << endl;
        temp = temp->next;
    }
}

int main()
{
    int choice, price;

    do
    {
        cout << "\n===== STOCK PRICE TRACKER =====";
        cout << "\n1. Record Price";
        cout << "\n2. Remove Latest Price";
        cout << "\n3. View Latest Price";
        cout << "\n4. Check Empty";
        cout << "\n5. Display History";
        cout << "\n6. Exit";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                cout << "Enter stock price: ";
                cin >> price;
                record(price);
                break;

            case 2:
                remove();
                break;

            case 3:
                latest();
                break;

            case 4:
                if (isEmpty())
                    cout << "Stack is empty!\n";
                else
                    cout << "Stack is not empty!\n";
                break;

            case 5:
                display();
                break;

            case 6:
                cout << "Thank you!\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}
