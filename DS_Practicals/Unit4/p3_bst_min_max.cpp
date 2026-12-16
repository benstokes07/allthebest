// Assignment 5 - Problem 3
// Write a Program to create a Binary Search Tree and Find Minimum/Maximum in BST.
//
// Time Complexity:
//   - Insert / findMin() / findMax(): O(h), where h is height of BST (O(log n) balanced, O(n) skewed)
// Space Complexity: O(n) for tree nodes + O(h) recursion stack for insert (O(1) auxiliary for iterative min/max)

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

int findMin(Node *root)
{
    if (root == NULL)
        return -1;
    while (root->left != NULL)
        root = root->left;
    return root->data;
}

int findMax(Node *root)
{
    if (root == NULL)
        return -1;
    while (root->right != NULL)
        root = root->right;
    return root->data;
}

int main()
{
    Node *root = NULL;
    int n, val;

    cout << "Enter number of nodes in BST: ";
    cin >> n;
    cout << "Enter values:\n";
    for (int i = 0; i < n; i++)
    {
        cin >> val;
        root = insert(root, val);
    }

    if (root == NULL)
    {
        cout << "BST is empty!\n";
        return 0;
    }

    cout << "Minimum value in BST: " << findMin(root) << endl;
    cout << "Maximum value in BST: " << findMax(root) << endl;

    return 0;
}
