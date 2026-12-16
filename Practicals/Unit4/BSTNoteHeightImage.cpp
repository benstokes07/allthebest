// Write a program to perform Binary Search Tree (BST) operations 
// (Count the total number of nodes, Compute the height of the BST, Mirror Image ).

#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *left, *right;
};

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

// Count total nodes
int countNodes(Node *root)
{
    if (root == NULL)
        return 0;

    return 1 + countNodes(root->left)
             + countNodes(root->right);
}

// Calculate height
int height(Node *root)
{
    if (root == NULL)
        return 0;

    int leftHeight = height(root->left);
    int rightHeight = height(root->right);

    return 1 + max(leftHeight, rightHeight);
}

// Find mirror image
void mirror(Node *root)
{
    if (root == NULL)
        return;

    Node *temp = root->left;
    root->left = root->right;
    root->right = temp;

    mirror(root->left);
    mirror(root->right);
}

// Display inorder
void display(Node *root)
{
    if (root == NULL)
        return;

    display(root->left);
    cout << root->data << " ";
    display(root->right);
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

    cout << "\nTotal Nodes = " << countNodes(root);
    cout << "\nHeight of BST = " << height(root);

    cout << "\nInorder before Mirror: ";
    display(root);

    mirror(root);

    cout << "\nInorder after Mirror: ";
    display(root);

    return 0;
}
