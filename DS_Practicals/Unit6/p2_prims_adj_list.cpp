// Assignment 9 - Problem 2
// Write a Program to implement Prim's algorithm to find minimum spanning tree
// of a user defined graph. Use Adjacency List to represent a graph.
//
// Time Complexity: O(V^2 + E) using linear scan for min key (O((V + E) log V) with min-heap)
// Space Complexity: O(V + E) for Adjacency List + O(V) for key, parent, and inMST arrays

#include <iostream>
#include <vector>
#include <climits>
using namespace std;

struct Edge
{
    int to;
    int weight;
};

int main()
{
    int V, E;
    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;

    vector<vector<Edge>> adj(V);
    cout << "Enter edges (u v weight):\n";
    for (int i = 0; i < E; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    vector<int> key(V, INT_MAX);
    vector<int> parent(V, -1);
    vector<bool> inMST(V, false);

    key[0] = 0;

    for (int count = 0; count < V - 1; count++)
    {
        int u = -1;
        for (int i = 0; i < V; i++)
        {
            if (!inMST[i] && (u == -1 || key[i] < key[u]))
                u = i;
        }

        inMST[u] = true;

        for (int j = 0; j < (int)adj[u].size(); j++)
        {
            int v = adj[u][j].to;
            int w = adj[u][j].weight;
            if (!inMST[v] && w < key[v])
            {
                key[v] = w;
                parent[v] = u;
            }
        }
    }

    int totalWeight = 0;
    cout << "\nMinimum Spanning Tree (Prim's Algorithm):\n";
    cout << "Edge\tWeight\n";
    for (int i = 1; i < V; i++)
    {
        cout << parent[i] << " - " << i << "\t" << key[i] << endl;
        totalWeight += key[i];
    }
    cout << "Total MST Weight: " << totalWeight << endl;

    return 0;
}
