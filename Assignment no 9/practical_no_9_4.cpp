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
        adj[u].push_back(make_pair(v, w)); // directed or undirected
        adj[v].push_back(make_pair(u, w)); // remove for directed graph
    }

    void dijkstra(int start, int end) {
        vector<int> dist(V, 999999);
        vector<bool> visited(V, false);

        priority_queue< pair<int,int>,
                        vector<pair<int,int> >,
                        greater<pair<int,int> > > pq;

        dist[start] = 0;
        pq.push(make_pair(0, start));

        while (!pq.empty()) {
            int u = pq.top().second;
            pq.pop();

            if (visited[u]) 
                continue;

            visited[u] = true;

            for (int i = 0; i < adj[u].size(); i++) {
                int v = adj[u][i].first;
                int w = adj[u][i].second;

                if (dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                    pq.push(make_pair(dist[v], v));
                }
            }
        }

        cout << "\nShortest distance from " << start << " to " << end 
             << " = " << dist[end] << endl;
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

    int start, end;
    cout << "\nEnter starting node: ";
    cin >> start;

    cout << "Enter ending node: ";
    cin >> end;

    g.dijkstra(start, end);

    return 0;
}

