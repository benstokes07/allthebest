// Assignment 9 - Problem 3
// Write a Program to implement Kruskal's algorithm to find the minimum spanning tree
// of a user defined graph. Use Adjacency List to represent a graph.
//
// Time Complexity: O(E log E) for sorting edges + O(E * alpha(V)) for Union-Find = O(E log E)
// Space Complexity: O(V + E) for Adjacency List, edge list, and Disjoint Set arrays

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct AdjNode
{
    int to;
    int weight;
};

struct Edge
{
    int u, v, w;
};

bool compareEdges(Edge a, Edge b)
{
    return a.w < b.w;
}

int findParent(int parent[], int i)
{
    if (parent[i] == i)
        return i;
    return parent[i] = findParent(parent, parent[i]);
}

void unionSets(int parent[], int rank[], int x, int y)
{
    int rx = findParent(parent, x);
    int ry = findParent(parent, y);
    if (rx == ry)
        return;

    if (rank[rx] < rank[ry])
        parent[rx] = ry;
    else if (rank[rx] > rank[ry])
        parent[ry] = rx;
    else
    {
        parent[ry] = rx;
        rank[rx]++;
    }
}

int main()
{
    int V, E;
    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;

    vector<vector<AdjNode>> adj(V);
    cout << "Enter edges (u v weight):\n";
    for (int i = 0; i < E; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    // Extract unique edges from adjacency list
    vector<Edge> edges;
    for (int u = 0; u < V; u++)
    {
        for (int j = 0; j < (int)adj[u].size(); j++)
        {
            int v = adj[u][j].to;
            int w = adj[u][j].weight;
            if (u < v)
                edges.push_back({u, v, w});
        }
    }

    sort(edges.begin(), edges.end(), compareEdges);

    int parent[100], rank[100];
    for (int i = 0; i < V; i++)
    {
        parent[i] = i;
        rank[i] = 0;
    }

    int totalWeight = 0;
    cout << "\nMinimum Spanning Tree (Kruskal's Algorithm):\n";
    cout << "Edge\tWeight\n";

    for (int i = 0; i < (int)edges.size(); i++)
    {
        int u = edges[i].u;
        int v = edges[i].v;
        int w = edges[i].w;

        if (findParent(parent, u) != findParent(parent, v))
        {
            cout << u << " - " << v << "\t" << w << endl;
            totalWeight += w;
            unionSets(parent, rank, u, v);
        }
    }

    cout << "Total MST Weight: " << totalWeight << endl;
    return 0;
}
