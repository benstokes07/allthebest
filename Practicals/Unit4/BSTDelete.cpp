// Write a Program to create a Binary Search Tree and perform the delete operations.

#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *left, *right;
};

// Insert node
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

// Find minimum node
Node* findMin(Node *root)
{
    while (root->left != NULL)
        root = root->left;

    return root;
}

// Delete node
Node* deleteNode(Node *root, int value)
{
    if (root == NULL)
        return root;

    if (value < root->data)
        root->left = deleteNode(root->left, value);

    else if (value > root->data)
        root->right = deleteNode(root->right, value);

    else
    {
        // No child
        if (root->left == NULL && root->right == NULL)
        {
            delete root;
            return NULL;
        }

        // One child
        else if (root->left == NULL)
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

        // Two children
        Node *temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteNode(root->right, temp->data);
    }

    return root;
}

// Inorder display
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

    cout << "\nBST before deletion: ";
    display(root);

    cout << "\nEnter value to delete: ";
    cin >> value;

    root = deleteNode(root, value);

    cout << "\nBST after deletion: ";
    display(root);

    return 0;
}
