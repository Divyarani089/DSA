#include <iostream>
#include <vector>
#include <climits> // For INT_MAX
using namespace std;

// Structure to represent an edge in adjacency list
struct AdjEdge {
    int dest;
    int weight;
};

// Function to find vertex with minimum distance value from
// set of vertices not yet processed
int minDistance(int dist[], bool sptSet[], int V) {
    int min = INT_MAX, min_index = -1;

    for (int v = 0; v < V; v++) {
        if (!sptSet[v] && dist[v] <= min) {
            min = dist[v];
            min_index = v;
        }
    }
    return min_index;
}

// Function to implement Dijkstra's algorithm
void dijkstra(vector<AdjEdge> adj[], int V, int src, int dest) {
    int dist[100];      // Shortest distance from source
    bool sptSet[100];   // Processed vertices
    int parent[100];    // To store path

    for (int i = 0; i < V; i++) {
        dist[i] = INT_MAX;
        sptSet[i] = false;
        parent[i] = -1;
    }

    dist[src] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = minDistance(dist, sptSet, V);
        if(u == -1) break; // No reachable vertex left
        sptSet[u] = true;

        // Update distance of adjacent vertices
        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i].dest;
            int weight = adj[u][i].weight;
            if (!sptSet[v] && dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                parent[v] = u;
            }
        }
    }

    // Print shortest distance
    if(dist[dest] == INT_MAX) {
        cout << "\nNo path exists from " << src << " to " << dest << endl;
        return;
    }

    cout << "\nShortest distance from node " << src << " to node " << dest << " is: " << dist[dest] << endl;

    // Print shortest path
    cout << "Shortest path: ";
    int path[100], count = 0;
    int temp = dest;
    while (temp != -1) {
        path[count++] = temp;
        temp = parent[temp];
    }
    for (int i = count - 1; i >= 0; i--) {
        cout << path[i];
        if (i != 0) cout << " -> ";
    }
    cout << endl;
}

int main() {
    int V, E;
    cout << "Enter number of vertices: ";
    cin >> V;

    vector<AdjEdge> adj[100]; // adjacency list

    cout << "Enter number of edges: ";
    cin >> E;

    cout << "Enter edges (u v weight):\n";
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;

        AdjEdge e1;
        e1.dest = v;
        e1.weight = w;
        adj[u].push_back(e1);

        // For undirected graph, add reverse edge
        AdjEdge e2;
        e2.dest = u;
        e2.weight = w;
        adj[v].push_back(e2);
    }

    int src, dest;
    cout << "Enter source node: ";
    cin >> src;
    cout << "Enter destination node: ";
    cin >> dest;

    dijkstra(adj, V, src, dest);

    return 0;
}

