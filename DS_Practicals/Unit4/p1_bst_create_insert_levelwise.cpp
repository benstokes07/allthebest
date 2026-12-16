// Assignment 5 - Problem 1
// Write a program to perform Binary Search Tree (BST) operations:
// Create, Insert, Levelwise display.
//
// Time Complexity:
//   - Insert: O(h) where h is height of BST (O(log n) balanced, O(n) skewed)
//   - Create (n nodes): O(n * h)
//   - Levelwise display: O(n)
// Space Complexity: O(n) for tree nodes + O(w) for BFS queue (w = max width, up to O(n))

#include <iostream>
#include <queue>
using namespace std;

struct Node
{
    int data;
    Node *left;
    Node *right;
};

Node *createNode(int val)
{
    return new Node{val, NULL, NULL};
}

Node *insert(Node *root, int val)
{
    if (root == NULL)
        return createNode(val);

    if (val < root->data)
        root->left = insert(root->left, val);
    else if (val > root->data)
        root->right = insert(root->right, val);

    return root;
}

void levelwiseDisplay(Node *root)
{
    if (root == NULL)
    {
        cout << "Tree is empty!\n";
        return;
    }

    queue<Node *> q;
    q.push(root);
    int level = 0;

    cout << "\nLevelwise Display:\n";
    while (!q.empty())
    {
        int size = q.size();
        cout << "Level " << level++ << ": ";
        for (int i = 0; i < size; i++)
        {
            Node *curr = q.front();
            q.pop();
            cout << curr->data << " ";

            if (curr->left != NULL)
                q.push(curr->left);
            if (curr->right != NULL)
                q.push(curr->right);
        }
        cout << endl;
    }
}

int main()
{
    Node *root = NULL;
    int choice, n, val;

    do
    {
        cout << "\n=== BST Operations ===";
        cout << "\n1. Create BST";
        cout << "\n2. Insert Node";
        cout << "\n3. Levelwise Display";
        cout << "\n4. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            root = NULL;
            cout << "Enter number of nodes: ";
            cin >> n;
            cout << "Enter values:\n";
            for (int i = 0; i < n; i++)
            {
                cin >> val;
                root = insert(root, val);
            }
            break;
        case 2:
            cout << "Enter value to insert: ";
            cin >> val;
            root = insert(root, val);
            break;
        case 3:
            levelwiseDisplay(root);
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
