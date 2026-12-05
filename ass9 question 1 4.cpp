#include <iostream>
#include <vector>
#include <climits>
using namespace std;

void dijkstra(vector<vector<int>>& graph, int V, int start) {
    vector<long long> dist(V, LLONG_MAX);
    vector<bool> visited(V, false);

    dist[start] = 0;

    for (int count = 0; count < V; count++) {
        int u = -1;
        long long minimum = LLONG_MAX;

        for (int i = 0; i < V; i++) {
            if (!visited[i] && dist[i] < minimum) {
                minimum = dist[i];
                u = i;
            }
        }

        if (u == -1)
            break;

        visited[u] = true;

        for (int v = 0; v < V; v++) {
            if (!visited[v] &&
                graph[u][v] != INT_MAX &&
                dist[u] + graph[u][v] < dist[v]) {

                dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    cout << "\nVertex\tShortest Distance\n";

    for (int i = 0; i < V; i++) {
        cout << i << "\t";

        if (dist[i] == LLONG_MAX)
            cout << "INF";
        else
            cout << dist[i];

        cout << endl;
    }
}

int main() {
    int V, E, u, v, w, start;

    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;

    vector<vector<int>> graph(V, vector<int>(V, INT_MAX));

    cout << "Enter source, destination and weight:\n";

    for (int i = 0; i < E; i++) {
        cin >> u >> v >> w;

        if (w < 0) {
            cout << "Negative weights are not allowed\n";
            return 0;
        }

        if (w < graph[u][v]) {
            graph[u][v] = w;
            graph[v][u] = w;
        }
    }

    cout << "Enter starting vertex: ";
    cin >> start;

    dijkstra(graph, V, start);

    return 0;
}
