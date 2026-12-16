// Assignment 9 - Problem 1
// Write a Program to accept a graph from a user and represent it with
// Adjacency Matrix and perform BFS and DFS traversals on it.
//
// Time Complexity:
//   - BFS / DFS using Adjacency Matrix: O(V^2), where V is number of vertices
// Space Complexity: O(V^2) for Adjacency Matrix + O(V) for visited array and queue/recursion stack

#include <iostream>
#include <queue>
using namespace std;

int adj[20][20];
bool visited[20];
int n;

void bfs(int start)
{
    for (int i = 0; i < n; i++)
        visited[i] = false;

    queue<int> q;
    visited[start] = true;
    q.push(start);

    cout << "BFS Traversal: ";
    while (!q.empty())
    {
        int curr = q.front();
        q.pop();
        cout << curr << " ";

        for (int i = 0; i < n; i++)
        {
            if (adj[curr][i] == 1 && !visited[i])
            {
                visited[i] = true;
                q.push(i);
            }
        }
    }
    cout << endl;
}

void dfsHelper(int u)
{
    visited[u] = true;
    cout << u << " ";
    for (int i = 0; i < n; i++)
    {
        if (adj[u][i] == 1 && !visited[i])
            dfsHelper(i);
    }
}

void dfs(int start)
{
    for (int i = 0; i < n; i++)
        visited[i] = false;

    cout << "DFS Traversal: ";
    dfsHelper(start);
    cout << endl;
}

int main()
{
    int edges, u, v, start;

    cout << "Enter number of vertices (0 to n-1): ";
    cin >> n;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            adj[i][j] = 0;

    cout << "Enter number of edges: ";
    cin >> edges;
    cout << "Enter edges (u v):\n";
    for (int i = 0; i < edges; i++)
    {
        cin >> u >> v;
        adj[u][v] = 1;
        adj[v][u] = 1; // Undirected graph
    }

    cout << "\nAdjacency Matrix:\n";
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
            cout << adj[i][j] << " ";
        cout << endl;
    }

    cout << "\nEnter starting vertex for BFS & DFS: ";
    cin >> start;

    bfs(start);
    dfs(start);

    return 0;
}
