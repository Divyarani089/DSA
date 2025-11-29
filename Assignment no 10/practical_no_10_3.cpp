#include <iostream>
#include <vector>
#include <climits> // For INT_MAX
using namespace std;

// Structure to represent an edge
struct Edge {
    int dest;
    int weight;
};

// Function to find the vertex with minimum key value
int minKey(int key[], bool mstSet[], int V) {
    int min = INT_MAX, min_index = -1;

    for (int v = 0; v < V; v++) {
        if (!mstSet[v] && key[v] < min) {
            min = key[v];
            min_index = v;
        }
    }
    return min_index;
}

void primMST(vector<Edge> adj[], int V) {
    int parent[100]; // Array to store MST
    int key[100];    // Key values to pick minimum weight edge
    bool mstSet[100]; // To represent vertices included in MST

    for (int i = 0; i < V; i++) {
        key[i] = INT_MAX;
        mstSet[i] = false;
        parent[i] = -1;
    }

    key[0] = 0; // Start from vertex 0

    for (int count = 0; count < V - 1; count++) {
        int u = minKey(key, mstSet, V);
        mstSet[u] = true;

        // Update key and parent for adjacent vertices
        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i].dest;
            int weight = adj[u][i].weight;
            if (!mstSet[v] && weight < key[v]) {
                key[v] = weight;
                parent[v] = u;
            }
        }
    }

    // Print MST
    int totalWeight = 0;
    cout << "\nEdges in Minimum Spanning Tree:\n";
    for (int i = 1; i < V; i++) {
        cout << parent[i] << " - " << i << " : " << key[i] << endl;
        totalWeight += key[i];
    }
    cout << "Total weight of MST: " << totalWeight << endl;
}

int main() {
    int V, E;
    cout << "Enter number of vertices: ";
    cin >> V;

    vector<Edge> adj[100]; // adjacency list

    cout << "Enter number of edges: ";
    cin >> E;

    cout << "Enter edges (u v weight):\n";
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        Edge e1 = {v, w};
        Edge e2 = {u, w}; // Because undirected
        adj[u].push_back(e1);
        adj[v].push_back(e2);
    }

    primMST(adj, V);

    return 0;
}

