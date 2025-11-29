#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class Edge {
public:
    int u, v, w;
};

class Graph {
    int V, E;
    vector< vector< pair<int,int> > > adj; // adjacency list
    vector<Edge> edges;                    // edge list for Kruskal

public:
    Graph(int v) {
        V = v;
        adj.resize(V);
    }

    void addEdge(int u, int v, int w) {
        adj[u].push_back(make_pair(v, w));
        adj[v].push_back(make_pair(u, w));

        Edge e;
        e.u = u;
        e.v = v;
        e.w = w;
        edges.push_back(e);
    }

    // ---- DSU (Disjoint Set Union) ----
    int findParent(int parent[], int i) {
        while (parent[i] != i)
            i = parent[i];
        return i;
    }

    void unionSet(int parent[], int rank[], int x, int y) {
        int xroot = findParent(parent, x);
        int yroot = findParent(parent, y);

        if (rank[xroot] < rank[yroot])
            parent[xroot] = yroot;
        else if (rank[xroot] > rank[yroot])
            parent[yroot] = xroot;
        else {
            parent[yroot] = xroot;
            rank[xroot]++;
        }
    }

    static bool compareEdges(Edge a, Edge b) {
        return a.w < b.w; // sort by weight
    }

    void kruskalMST() {
        int parent[V], rank[V];

        for (int i = 0; i < V; i++) {
            parent[i] = i;
            rank[i] = 0;
        }

        // Sort edges by weight
        sort(edges.begin(), edges.end(), compareEdges);

        cout << "\nMinimum Spanning Tree (Kruskal's Algorithm):\n";
        int totalCost = 0;

        vector<Edge> result;

        for (int i = 0; i < edges.size(); i++) {
            int u = edges[i].u;
            int v = edges[i].v;
            int w = edges[i].w;

            int set1 = findParent(parent, u);
            int set2 = findParent(parent, v);

            // If including this edge does not form a cycle
            if (set1 != set2) {
                result.push_back(edges[i]);
                totalCost += w;
                unionSet(parent, rank, set1, set2);
            }
        }

        for (int i = 0; i < result.size(); i++) {
            cout << result[i].u << " -- " << result[i].v
                 << "  weight = " << result[i].w << endl;
        }

        cout << "\nTotal Minimum Cost = " << totalCost << endl;
    }
};

int main() {
    int V, E;
    cout << "Enter number of vertices: ";
    cin >> V;

    Graph g(V);

    cout << "Enter number of edges: ";
    cin >> E;

    cout << "\nEnter edges (u v weight):\n";
    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        g.addEdge(u, v, w);
    }

    g.kruskalMST();

    return 0;
}

