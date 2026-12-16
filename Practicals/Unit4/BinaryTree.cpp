// Write a Program to create a Binary Tree and perform following Nonrecursive operations on it. 
// a. Inorder Traversal b. Preorder Traversal c. Display Number of Leaf Nodes d. Mirror Image

#include <iostream>
#include <stack>
using namespace std;

struct Node
{
    int data;
    Node *left, *right;
};

Node* createNode(int value)
{
    Node *temp = new Node;
    temp->data = value;
    temp->left = temp->right = NULL;
    return temp;
}

// Create Binary Tree
Node* create()
{
    int value;
    cout << "Enter data (-1 for no node): ";
    cin >> value;

    if (value == -1)
        return NULL;

    Node *root = createNode(value);

    cout << "Left child of " << value << endl;
    root->left = create();

    cout << "Right child of " << value << endl;
    root->right = create();

    return root;
}

// Non-recursive Inorder
void inorder(Node *root)
{
    stack<Node*> s;
    Node *temp = root;

    while (temp != NULL || !s.empty())
    {
        while (temp != NULL)
        {
            s.push(temp);
            temp = temp->left;
        }

        temp = s.top();
        s.pop();

        cout << temp->data << " ";
        temp = temp->right;
    }
}

// Non-recursive Preorder
void preorder(Node *root)
{
    if (root == NULL)
        return;

    stack<Node*> s;
    s.push(root);

    while (!s.empty())
    {
        Node *temp = s.top();
        s.pop();

        cout << temp->data << " ";

        if (temp->right != NULL)
            s.push(temp->right);

        if (temp->left != NULL)
            s.push(temp->left);
    }
}

// Count Leaf Nodes
int countLeaf(Node *root)
{
    if (root == NULL)
        return 0;

    if (root->left == NULL && root->right == NULL)
        return 1;

    return countLeaf(root->left) + countLeaf(root->right);
}

// Mirror Image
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

int main()
{
    Node *root = NULL;

    cout << "Create Binary Tree\n";
    root = create();

    cout << "\nInorder Traversal: ";
    inorder(root);

    cout << "\nPreorder Traversal: ";
    preorder(root);

    cout << "\nNumber of Leaf Nodes: " << countLeaf(root);

    mirror(root);

    cout << "\nInorder after Mirror: ";
    inorder(root);

    return 0;
}
