#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Structure to represent an edge
struct Edge {
    int u, v, weight;
};

// Find set of an element i (with path compression)
int findSet(int parent[], int i) {
    if (parent[i] != i)
        parent[i] = findSet(parent, parent[i]);
    return parent[i];
}

// Union of two sets u and v
void unionSets(int parent[], int rank[], int u, int v) {
    int setU = findSet(parent, u);
    int setV = findSet(parent, v);

    if (rank[setU] < rank[setV])
        parent[setU] = setV;
    else if (rank[setU] > rank[setV])
        parent[setV] = setU;
    else {
        parent[setV] = setU;
        rank[setU]++;
    }
}

// Compare function for sorting edges by weight
bool compareEdges(Edge a, Edge b) {
    return a.weight < b.weight;
}

int main() {
    int V;
    cout << "Enter number of vertices: ";
    cin >> V;

    int adj[100][100]; // Assuming max 100 vertices
    cout << "Enter adjacency matrix (0 if no edge):\n";
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            cin >> adj[i][j];
        }
    }

    // Store all edges
    vector<Edge> edges;
    for (int i = 0; i < V; i++) {
        for (int j = i + 1; j < V; j++) { // upper triangle for undirected
            if (adj[i][j] != 0) {
                Edge e;
                e.u = i;
                e.v = j;
                e.weight = adj[i][j];
                edges.push_back(e);
            }
        }
    }

    // Sort edges by weight
    sort(edges.begin(), edges.end(), compareEdges);

    // Initialize sets
    int parent[100], rank[100];
    for (int i = 0; i < V; i++) {
        parent[i] = i;
        rank[i] = 0;
    }

    vector<Edge> mst;
    int mstWeight = 0;

    // Kruskal's algorithm
    for (size_t i = 0; i < edges.size(); i++) {
        int uSet = findSet(parent, edges[i].u);
        int vSet = findSet(parent, edges[i].v);

        if (uSet != vSet) { // if no cycle
            mst.push_back(edges[i]);
            mstWeight += edges[i].weight;
            unionSets(parent, rank, uSet, vSet);
        }
    }

    cout << "\nEdges in Minimum Spanning Tree:\n";
    for (size_t i = 0; i < mst.size(); i++) {
        cout << mst[i].u << " - " << mst[i].v << " : " << mst[i].weight << endl;
    }
    cout << "Total weight of MST: " << mstWeight << endl;

    return 0;
}

