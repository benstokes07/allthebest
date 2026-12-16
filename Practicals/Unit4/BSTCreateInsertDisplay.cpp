// Write a program to perform Binary Search Tree (BST) operations 
// (Create, Insert, Levelwise display ) 
 
#include <iostream>
#include <queue>
using namespace std;

struct Node
{
    int data;
    Node *left, *right;
};

Node* createNode(int value)
{
    Node *newNode = new Node;
    newNode->data = value;
    newNode->left = newNode->right = NULL;
    return newNode;
}

Node* insert(Node *root, int value)
{
    if (root == NULL)
        return createNode(value);

    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);

    return root;
}

void levelwiseDisplay(Node *root)
{
    if (root == NULL)
    {
        cout << "Tree is Empty!";
        return;
    }

    queue<Node*> q;
    q.push(root);

    cout << "Levelwise Display:\n";

    while (!q.empty())
    {
        int n = q.size();

        while (n--)
        {
            Node *temp = q.front();
            q.pop();

            cout << temp->data << " ";

            if (temp->left != NULL)
                q.push(temp->left);

            if (temp->right != NULL)
                q.push(temp->right);
        }

        cout << endl;
    }
}

int main()
{
    Node *root = NULL;
    int choice, value;

    do
    {
        cout << "\n1. Create BST";
        cout << "\n2. Insert Node";
        cout << "\n3. Levelwise Display";
        cout << "\n4. Exit";
        cout << "\nEnter Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                root = NULL;
                cout << "Enter number of nodes: ";
                int n;
                cin >> n;

                cout << "Enter values: ";
                for (int i = 0; i < n; i++)
                {
                    cin >> value;
                    root = insert(root, value);
                }
                break;

            case 2:
                cout << "Enter value to insert: ";
                cin >> value;
                root = insert(root, value);
                cout << "Node Inserted!\n";
                break;

            case 3:
                levelwiseDisplay(root);
                break;

            case 4:
                cout << "Program Terminated!";
                break;

            default:
                cout << "Invalid Choice!";
        }

    } while (choice != 4);

    return 0;
}

