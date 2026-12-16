// Assignment 5 - Problem 4
// Write a Program to create a Binary Tree and perform following Nonrecursive operations:
// a. Inorder Traversal
// b. Preorder Traversal
// c. Display Number of Leaf Nodes
// d. Mirror Image
//
// Time Complexity:
//   - Create / Non-recursive Inorder / Preorder / Leaf Count / Mirror: O(n) each
// Space Complexity: O(n) for tree nodes + O(h) to O(n) for explicit stack/queue

#include <iostream>
#include <stack>
#include <queue>
using namespace std;

struct Node
{
    int data;
    Node *left;
    Node *right;
};

// Create Binary Tree level-wise using queue
Node *createBinaryTree()
{
    int val;
    cout << "Enter root value (-1 for NULL): ";
    cin >> val;
    if (val == -1)
        return NULL;

    Node *root = new Node{val, NULL, NULL};
    queue<Node *> q;
    q.push(root);

    while (!q.empty())
    {
        Node *curr = q.front();
        q.pop();

        int leftVal, rightVal;
        cout << "Enter left child of " << curr->data << " (-1 for NULL): ";
        cin >> leftVal;
        if (leftVal != -1)
        {
            curr->left = new Node{leftVal, NULL, NULL};
            q.push(curr->left);
        }

        cout << "Enter right child of " << curr->data << " (-1 for NULL): ";
        cin >> rightVal;
        if (rightVal != -1)
        {
            curr->right = new Node{rightVal, NULL, NULL};
            q.push(curr->right);
        }
    }
    return root;
}

// a. Non-recursive Inorder Traversal
void nonRecursiveInorder(Node *root)
{
    stack<Node *> s;
    Node *curr = root;

    cout << "Inorder: ";
    while (curr != NULL || !s.empty())
    {
        while (curr != NULL)
        {
            s.push(curr);
            curr = curr->left;
        }
        curr = s.top();
        s.pop();
        cout << curr->data << " ";
        curr = curr->right;
    }
    cout << endl;
}

// b. Non-recursive Preorder Traversal
void nonRecursivePreorder(Node *root)
{
    if (root == NULL)
        return;

    stack<Node *> s;
    s.push(root);

    cout << "Preorder: ";
    while (!s.empty())
    {
        Node *curr = s.top();
        s.pop();
        cout << curr->data << " ";

        if (curr->right != NULL)
            s.push(curr->right);
        if (curr->left != NULL)
            s.push(curr->left);
    }
    cout << endl;
}

// c. Non-recursive Count Leaf Nodes
int countLeafNodes(Node *root)
{
    if (root == NULL)
        return 0;

    int count = 0;
    stack<Node *> s;
    s.push(root);

    while (!s.empty())
    {
        Node *curr = s.top();
        s.pop();

        if (curr->left == NULL && curr->right == NULL)
            count++;

        if (curr->right != NULL)
            s.push(curr->right);
        if (curr->left != NULL)
            s.push(curr->left);
    }
    return count;
}

// d. Non-recursive Mirror Image
void nonRecursiveMirror(Node *root)
{
    if (root == NULL)
        return;

    stack<Node *> s;
    s.push(root);

    while (!s.empty())
    {
        Node *curr = s.top();
        s.pop();

        swap(curr->left, curr->right);

        if (curr->left != NULL)
            s.push(curr->left);
        if (curr->right != NULL)
            s.push(curr->right);
    }
}

int main()
{
    Node *root = createBinaryTree();
    int choice;

    do
    {
        cout << "\n=== Binary Tree Non-Recursive Operations ===";
        cout << "\n1. Inorder Traversal";
        cout << "\n2. Preorder Traversal";
        cout << "\n3. Display Number of Leaf Nodes";
        cout << "\n4. Mirror Image";
        cout << "\n5. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            nonRecursiveInorder(root);
            break;
        case 2:
            nonRecursivePreorder(root);
            break;
        case 3:
            cout << "Number of Leaf Nodes: " << countLeafNodes(root) << endl;
            break;
        case 4:
            nonRecursiveMirror(root);
            cout << "Tree mirrored! ";
            nonRecursiveInorder(root);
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
