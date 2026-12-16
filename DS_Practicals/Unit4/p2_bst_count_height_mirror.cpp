// Assignment 5 - Problem 2
// Write a program to perform Binary Search Tree (BST) operations:
// Count total number of nodes, Compute height of the BST, Mirror Image.
//
// Time Complexity:
//   - countNodes(), height(), mirror(), inorder(): O(n) each
// Space Complexity: O(n) for tree nodes + O(h) recursion stack (h = height of BST)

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

int countNodes(Node *root)
{
    if (root == NULL)
        return 0;
    return 1 + countNodes(root->left) + countNodes(root->right);
}

int height(Node *root)
{
    if (root == NULL)
        return 0;
    int lh = height(root->left);
    int rh = height(root->right);
    return (lh > rh ? lh : rh) + 1;
}

void mirror(Node *root)
{
    if (root == NULL)
        return;
    swap(root->left, root->right);
    mirror(root->left);
    mirror(root->right);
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
    int n, val;

    cout << "Enter number of nodes in BST: ";
    cin >> n;
    cout << "Enter values:\n";
    for (int i = 0; i < n; i++)
    {
        cin >> val;
        root = insert(root, val);
    }

    cout << "\nInorder Traversal (Original): ";
    inorder(root);

    cout << "\nTotal number of nodes: " << countNodes(root);
    cout << "\nHeight of BST: " << height(root);

    mirror(root);
    cout << "\nInorder Traversal (Mirror Image): ";
    inorder(root);
    cout << endl;

    return 0;
}
