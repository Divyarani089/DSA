#include <iostream>
#include <vector>
#include <queue>
#include <utility>

using namespace std;

class Graph {
    int V;
    vector< vector< pair<int,int> > > adj;

public:
    Graph(int v) {
        V = v;
        adj.resize(V);
    }

    void addEdge(int u, int v, int w) {
        adj[u].push_back(make_pair(v, w));
        adj[v].push_back(make_pair(u, w)); // Undirected graph
    }

    void primMST(int start) {
        vector<int> key(V, 999999);
        vector<int> parent(V, -1);
        vector<bool> inMST(V, false);

        priority_queue< pair<int,int>, 
                        vector<pair<int,int> >, 
                        greater<pair<int,int> > > pq;

        key[start] = 0;
        pq.push(make_pair(0, start));

        while (!pq.empty()) {
            int u = pq.top().second;
            pq.pop();

            if (inMST[u] == true)
                continue;

            inMST[u] = true;

            for (int i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i].first;
                int w = adj[u][i].second;

                if (inMST[v] == false && w < key[v]) {
                    key[v] = w;
                    parent[v] = u;
                    pq.push(make_pair(key[v], v));
                }
            }
        }

        cout << "\nMinimum Spanning Tree:\n";
        int total = 0;

        for (int i = 0; i < V; i++) {
            if (parent[i] != -1) {
                cout << parent[i] << " -- " << i 
                     << "  weight = " << key[i] << endl;
                total += key[i];
            }
        }

        cout << "\nTotal Minimum Cost = " << total << endl;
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

    int start;
    cout << "\nEnter starting vertex: ";
    cin >> start;

    g.primMST(start);

    return 0;
}

