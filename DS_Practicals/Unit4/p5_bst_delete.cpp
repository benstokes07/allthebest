// Assignment 5 - Problem 5
// Write a Program to create a Binary Search Tree and perform the delete operations.
//
// Time Complexity:
//   - Insert / Delete: O(h), where h is height of BST (O(log n) balanced, O(n) skewed)
//   - Inorder display: O(n)
// Space Complexity: O(n) for tree nodes + O(h) recursion stack

#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *left;
    Node *right;
};

Node *insert(Node *root, int val)
{
    if (root == NULL)
        return new Node{val, NULL, NULL};

    if (val < root->data)
        root->left = insert(root->left, val);
    else if (val > root->data)
        root->right = insert(root->right, val);

    return root;
}

Node *findMinNode(Node *root)
{
    while (root->left != NULL)
        root = root->left;
    return root;
}

Node *deleteNode(Node *root, int key)
{
    if (root == NULL)
        return NULL;

    if (key < root->data)
        root->left = deleteNode(root->left, key);
    else if (key > root->data)
        root->right = deleteNode(root->right, key);
    else
    {
        // Case 1 & 2: 0 or 1 child
        if (root->left == NULL)
        {
            Node *temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == NULL)
        {
            Node *temp = root->left;
            delete root;
            return temp;
        }

        // Case 3: 2 children
        Node *succ = findMinNode(root->right);
        root->data = succ->data;
        root->right = deleteNode(root->right, succ->data);
    }
    return root;
}

void inorder(Node *root)
{
    if (root == NULL)
        return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

int main()
{
    Node *root = NULL;
    int n, val, choice;

    cout << "Enter number of initial nodes in BST: ";
    cin >> n;
    cout << "Enter values:\n";
    for (int i = 0; i < n; i++)
    {
        cin >> val;
        root = insert(root, val);
    }

    do
    {
        cout << "\n1. Delete a Node\n2. Display Inorder\n3. Exit\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "Enter value to delete: ";
            cin >> val;
            root = deleteNode(root, val);
            cout << "Updated Inorder: ";
            inorder(root);
            cout << endl;
            break;
        case 2:
            cout << "Inorder: ";
            inorder(root);
            cout << endl;
            break;
        case 3:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 3);

    return 0;
}
