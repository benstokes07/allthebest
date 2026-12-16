// Write a Program to implement Dijkstra’s algorithm to find shortest distance 
// between two nodes of a user defined graph. Use Adjacency List to represent a graph. 


#include <iostream>
#include <vector>
#include <queue>
#include <climits>
using namespace std;

int main()
{
    int n, e;
    vector<pair<int, int>> adj[20];

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter number of edges: ";
    cin >> e;

    cout << "Enter edges (u v weight):\n";

    for(int i = 0; i < e; i++)
    {
        int u, v, w;
        cin >> u >> v >> w;

        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    int src, dest;

    cout << "Enter source and destination: ";
    cin >> src >> dest;

    int dist[20];

    for(int i = 0; i < n; i++)
        dist[i] = INT_MAX;

    priority_queue<pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while(!pq.empty())
    {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if(d > dist[u])
            continue;

        for(auto x : adj[u])
        {
            int v = x.first;
            int w = x.second;

            if(dist[u] + w < dist[v])
            {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }

    if(dist[dest] == INT_MAX)
        cout << "No path exists!";
    else
        cout << "Shortest Distance = " << dist[dest];

    return 0;
}

