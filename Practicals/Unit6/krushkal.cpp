// Write a Program to implement Kruskal’s algorithm to find the minimum spanning tree 
// of a user defined graph. Use Adjacency List to represent a graph.


#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge
{
    int u, v, w;
};

int parent[20];

int find(int x)
{
    while(parent[x] != x)
        x = parent[x];

    return x;
}

int main()
{
    int n, e;
    vector<Edge> edges;

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter number of edges: ";
    cin >> e;

    cout << "Enter edges (u v weight):\n";

    for(int i = 0; i < e; i++)
    {
        Edge temp;
        cin >> temp.u >> temp.v >> temp.w;
        edges.push_back(temp);
    }

    // Sort edges by weight
    sort(edges.begin(), edges.end(),
         [](Edge a, Edge b)
         {
             return a.w < b.w;
         });

    // Initialize parent array
    for(int i = 0; i < n; i++)
        parent[i] = i;

    int cost = 0, count = 0;

    cout << "\nMinimum Spanning Tree:\n";

    for(int i = 0; i < e; i++)
    {
        int a = find(edges[i].u);
        int b = find(edges[i].v);

        if(a != b)
        {
            cout << edges[i].u << " - "
                 << edges[i].v << " : "
                 << edges[i].w << endl;

            cost += edges[i].w;
            parent[a] = b;
            count++;
        }

        if(count == n - 1)
            break;
    }

    if(count == n - 1)
        cout << "Minimum Cost = " << cost;
    else
        cout << "Graph is not connected!";

    return 0;
}

