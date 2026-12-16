// Write a Program to implement Prim’s algorithm to find minimum spanning tree of a user defined graph. 
// Use Adjacency List to represent a graph.


#include <iostream> 
#include <vector>
using namespace std;

int main()
{
    int n, e;

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter number of edges: ";
    cin >> e;

    vector<pair<int, int>> adj[20];

    cout << "Enter edges (source destination weight):\n";

    for (int i = 0; i < e; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;

        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    int visited[20] = {0};
    visited[0] = 1;

    int count = 0, total = 0;

    cout << "\nEdges in Minimum Spanning Tree:\n";

    while (count < n - 1)
    {
        int minWeight = 9999;
        int x = -1, y = -1;

        for (int i = 0; i < n; i++)
        {
            if (visited[i] == 1)
            {
                for (auto edge : adj[i])
                {
                    int v = edge.first;
                    int w = edge.second;

                    if (visited[v] == 0 && w < minWeight)
                    {
                        minWeight = w;
                        x = i;
                        y = v;
                    }
                }
            }
        }

        if (x == -1)
        {
            cout << "Graph is not connected!";
            return 0;
        }

        cout << x << " - " << y
             << " : " << minWeight << endl;

        visited[y] = 1;
        total += minWeight;
        count++;
    }

    cout << "\nMinimum Cost = " << total;

    return 0;
}

