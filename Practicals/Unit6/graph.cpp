// Write a Program to accept a graph from a user and represent it with Adjacency Matrix 
// and perform BFS and DFS traversals on it.

#include <iostream>
#include <queue> 
using namespace std;

int a[10][10], visited[10], n;

// BFS Traversal
void BFS(int start)
{
    queue<int> q;

    for (int i = 0; i < n; i++)
        visited[i] = 0;

    q.push(start);
    visited[start] = 1;

    cout << "BFS: ";

    while (!q.empty())
    {
        int v = q.front();
        q.pop();

        cout << v << " ";

        for (int i = 0; i < n; i++)
        {
            if (a[v][i] == 1 && visited[i] == 0)
            {
                q.push(i);
                visited[i] = 1;
            }
        }
    }
}

// DFS Traversal
void DFS(int v)
{
    cout << v << " ";
    visited[v] = 1;

    for (int i = 0; i < n; i++)
    {
        if (a[v][i] == 1 && visited[i] == 0)
        {
            DFS(i);
        }
    }
}

int main()
{
    int start;

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter adjacency matrix:\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> a[i][j];
        }
    }

    cout << "\nAdjacency Matrix:\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cout << a[i][j] << " ";
        }
        cout << endl;
    }

    cout << "\nEnter starting vertex (0 to " << n-1 << "): ";
    cin >> start;

    BFS(start);

    for (int i = 0; i < n; i++)
        visited[i] = 0;

    cout << "\nDFS: ";
    DFS(start);

    return 0;
}
