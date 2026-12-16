// Assignment 9 - Problem 4
// Write a Program to implement Dijkstra's algorithm to find shortest distance
// between two nodes of a user defined graph. Use Adjacency List to represent a graph.
//
// Time Complexity: O(V^2 + E) using linear scan for min distance (O((V + E) log V) with min-heap)
// Space Complexity: O(V + E) for Adjacency List + O(V) for dist and visited arrays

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
        adj[v].push_back({u, w}); // Undirected graph
    }

    int src, dest;
    cout << "Enter source and destination vertices: ";
    cin >> src >> dest;

    vector<int> dist(V, INT_MAX);
    vector<bool> visited(V, false);
    dist[src] = 0;

    for (int count = 0; count < V - 1; count++)
    {
        int u = -1;
        for (int i = 0; i < V; i++)
        {
            if (!visited[i] && (u == -1 || dist[i] < dist[u]))
                u = i;
        }

        if (u == -1 || dist[u] == INT_MAX)
            break;

        visited[u] = true;

        for (int j = 0; j < (int)adj[u].size(); j++)
        {
            int v = adj[u][j].to;
            int w = adj[u][j].weight;
            if (!visited[v] && dist[u] + w < dist[v])
                dist[v] = dist[u] + w;
        }
    }

    if (dist[dest] == INT_MAX)
        cout << "No path exists between " << src << " and " << dest << ".\n";
    else
        cout << "Shortest distance from " << src << " to " << dest << " is: " << dist[dest] << endl;

    return 0;
}
