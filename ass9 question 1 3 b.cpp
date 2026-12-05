#include <iostream>
#include <vector>
#include <climits>
using namespace std;

void prim(vector<vector<int>>& graph, int V) {
    vector<int> key(V, INT_MAX);
    vector<int> parent(V, -1);
    vector<bool> visited(V, false);

    key[0] = 0;

    for (int count = 0; count < V; count++) {
        int u = -1;
        int minimum = INT_MAX;

        for (int i = 0; i < V; i++) {
            if (!visited[i] && key[i] < minimum) {
                minimum = key[i];
                u = i;
            }
        }

        if (u == -1) {
            cout << "MST does not exist (Disconnected graph)\n";
            return;
        }

        visited[u] = true;

        for (int v = 0; v < V; v++) {
            if (graph[u][v] != INT_MAX &&
                !visited[v] &&
                graph[u][v] < key[v]) {

                key[v] = graph[u][v];
                parent[v] = u;
            }
        }
    }

    int totalCost = 0;

    cout << "Edges in Minimum Spanning Tree:\n";

    for (int i = 1; i < V; i++) {
        cout << parent[i] << " - " << i
             << " : " << key[i] << endl;

        totalCost += key[i];
    }

    cout << "Minimum Cost: " << totalCost << endl;
}

int main() {
    int V, E, u, v, w;

    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;

    if (V <= 0)
        return 0;

    vector<vector<int>> graph(V, vector<int>(V, INT_MAX));

    cout << "Enter source, destination and weight:\n";

    for (int i = 0; i < E; i++) {
        cin >> u >> v >> w;

        if (w < graph[u][v]) {
            graph[u][v] = w;
            graph[v][u] = w;
        }
    }

    prim(graph, V);

    return 0;
}
