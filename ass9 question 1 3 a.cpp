#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
    int u, v, weight;
};

bool compare(Edge a, Edge b) {
    return a.weight < b.weight;
}

int findParent(vector<int>& parent, int x) {
    if (parent[x] == x)
        return x;

    return parent[x] = findParent(parent, parent[x]);
}

void kruskal(vector<Edge>& edges, int V) {
    sort(edges.begin(), edges.end(), compare);

    vector<int> parent(V);

    for (int i = 0; i < V; i++)
        parent[i] = i;

    int totalCost = 0;
    int count = 0;

    cout << "Selected edges:\n";

    for (Edge e : edges) {
        int p1 = findParent(parent, e.u);
        int p2 = findParent(parent, e.v);

        if (p1 != p2) {
            cout << e.u << " - " << e.v
                 << " : " << e.weight << endl;

            totalCost += e.weight;
            parent[p1] = p2;
            count++;

            if (count == V - 1)
                break;
        }
    }

    if (count == V - 1)
        cout << "Minimum Cost: " << totalCost << endl;
    else
        cout << "MST does not exist (Disconnected graph)\n";
}

int main() {
    int V, E;

    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;

    vector<Edge> edges(E);

    cout << "Enter source, destination and weight:\n";

    for (int i = 0; i < E; i++) {
        cin >> edges[i].u
            >> edges[i].v
            >> edges[i].weight;
    }

    kruskal(edges, V);

    return 0;
}
