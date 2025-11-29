#include <iostream>
#include <queue>
using namespace std;

#define MAX 20

class Graph {
    int adj[MAX][MAX];
    int n;   // number of vertices

public:
    Graph() {
        n = 0;
        // initialize matrix with 0
        for(int i = 0; i < MAX; i++)
            for(int j = 0; j < MAX; j++)
                adj[i][j] = 0;
    }

    void acceptGraph() {
        cout << "Enter number of vertices: ";
        cin >> n;

        cout << "\nEnter adjacency matrix (0/1):\n";
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {
                cin >> adj[i][j];
            }
        }
    }

    void BFS(int start) {
        int visited[MAX] = {0};
        queue<int> q;

        cout << "\nBFS Traversal: ";

        visited[start] = 1;
        q.push(start);

        while(!q.empty()) {
            int v = q.front();
            q.pop();
            cout << v << " ";

            for(int i = 0; i < n; i++) {
                if(adj[v][i] == 1 && visited[i] == 0) {
                    visited[i] = 1;
                    q.push(i);
                }
            }
        }
    }

    void DFS_Util(int v, int visited[]) {
        visited[v] = 1;
        cout << v << " ";

        for(int i = 0; i < n; i++) {
            if(adj[v][i] == 1 && visited[i] == 0) {
                DFS_Util(i, visited);
            }
        }
    }

    void DFS(int start) {
        int visited[MAX] = {0};
        cout << "\nDFS Traversal: ";
        DFS_Util(start, visited);
    }
};

int main() {
    Graph g;
    g.acceptGraph();

    int start;
    cout << "\nEnter starting vertex for BFS & DFS: ";
    cin >> start;

    g.BFS(start);
    g.DFS(start);

    cout << endl;
    return 0;
}

