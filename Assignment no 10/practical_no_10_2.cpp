#include <iostream>
#include <limits.h> // For INT_MAX
using namespace std;

int V;

// Function to find vertex with minimum distance value, from
// the set of vertices not yet included in shortest path tree
int minDistance(int dist[], bool sptSet[]) {
    int min = INT_MAX, min_index = -1;

    for (int v = 0; v < V; v++) {
        if (!sptSet[v] && dist[v] <= min) {
            min = dist[v];
            min_index = v;
        }
    }
    return min_index;
}

void dijkstra(int graph[100][100], int src, int dest) {
    int dist[100];   // Shortest distance from source
    bool sptSet[100]; // Shortest path tree set
    int parent[100]; // To store shortest path

    for (int i = 0; i < V; i++) {
        dist[i] = INT_MAX;
        sptSet[i] = false;
        parent[i] = -1;
    }

    dist[src] = 0;

    for (int count = 0; count < V - 1; count++) {
        int u = minDistance(dist, sptSet);
        sptSet[u] = true;

        for (int v = 0; v < V; v++) {
            if (!sptSet[v] && graph[u][v] && dist[u] != INT_MAX
                && dist[u] + graph[u][v] < dist[v]) {
                dist[v] = dist[u] + graph[u][v];
                parent[v] = u;
            }
        }
    }

    // Print the shortest distance
    cout << "\nShortest distance from node " << src << " to node " << dest << " is: " << dist[dest] << endl;

    // Print the shortest path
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
    cout << "Enter number of vertices: ";
    cin >> V;

    int graph[100][100];
    cout << "Enter adjacency matrix (0 if no edge):\n";
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            cin >> graph[i][j];
        }
    }

    int src, dest;
    cout << "Enter source node: ";
    cin >> src;
    cout << "Enter destination node: ";
    cin >> dest;

    dijkstra(graph, src, dest);

    return 0;
}

