#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Structure to represent an edge
struct Edge {
    int u, v, weight;
};

// Structure to represent adjacency list edge
struct AdjEdge {
    int dest;
    int weight;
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
    int V, E;
    cout << "Enter number of vertices: ";
    cin >> V;

    cout << "Enter number of edges: ";
    cin >> E;

    vector<AdjEdge> adj[100]; // Adjacency list
    vector<Edge> edges;       // List of all edges

    cout << "Enter edges (u v weight):\n";
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;

        // Add to adjacency list
        AdjEdge e1;
        e1.dest = v;
        e1.weight = w;
        adj[u].push_back(e1);

        AdjEdge e2;
        e2.dest = u;
        e2.weight = w;
        adj[v].push_back(e2);

        // Add to edge list for Kruskal
        Edge e;
        e.u = u;
        e.v = v;
        e.weight = w;
        edges.push_back(e);
    }

    // Sort edges by weight
    sort(edges.begin(), edges.end(), compareEdges);

    // Initialize disjoint sets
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

    // Print MST
    cout << "\nEdges in Minimum Spanning Tree:\n";
    for (size_t i = 0; i < mst.size(); i++) {
        cout << mst[i].u << " - " << mst[i].v << " : " << mst[i].weight << endl;
    }
    cout << "Total weight of MST: " << mstWeight << endl;

    return 0;
}

