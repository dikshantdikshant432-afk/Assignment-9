#include <iostream>
#include <vector>
using namespace std;

void DFS(vector<vector<int>>& adj,
         vector<bool>& visited, int node) {

    visited[node] = true;
    cout << node << " ";

    for (int neighbour : adj[node]) {
        if (!visited[neighbour])
            DFS(adj, visited, neighbour);
    }
}

int main() {
    int V, E, u, v, start;

    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;

    vector<vector<int>> adj(V);
    vector<bool> visited(V, false);

    cout << "Enter edges:\n";
    for (int i = 0; i < E; i++) {
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    cout << "Enter starting vertex: ";
    cin >> start;

    cout << "DFS Traversal: ";
    DFS(adj, visited, start);

    return 0;
}
