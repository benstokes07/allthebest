// Write a Program to create a Binary Tree Search and Find Minimum/Maximum in BST 

#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *left, *right;
};

// Insert node in BST
Node* insert(Node *root, int value)
{
    if (root == NULL)
    {
        Node *temp = new Node;
        temp->data = value;
        temp->left = temp->right = NULL;
        return temp;
    }

    if (value < root->data)
        root->left = insert(root->left, value);
    else if (value > root->data)
        root->right = insert(root->right, value);

    return root;
}

// Find minimum value
int findMin(Node *root)
{
    while (root->left != NULL)
        root = root->left;

    return root->data;
}

// Find maximum value
int findMax(Node *root)
{
    while (root->right != NULL)
        root = root->right;

    return root->data;
}

int main()
{
    Node *root = NULL;
    int n, value;

    cout << "Enter number of nodes: ";
    cin >> n;

    cout << "Enter values: ";

    for (int i = 0; i < n; i++)
    {
        cin >> value;
        root = insert(root, value);
    }

    cout << "\nMinimum Value = " << findMin(root);
    cout << "\nMaximum Value = " << findMax(root);

    return 0;
}
