#include <iostream>
#include <vector>
#include <queue>
#include <limits>

using namespace std;

class Edge {
public:
    int dest;
    int delay;

    Edge(int d, int del) {
        dest = d;
        delay = del;
    }
};

class Graph {
    int V;
    vector<vector<Edge>> adj;

public:
    Graph(int v) {
        V = v;
        adj.resize(V);
    }

    void addEdge(int src, int dest, int delay) {
        adj[src].push_back(Edge(dest, delay));
    }

    void dijkstra(int src, int dest) {
        vector<int> dist(V, numeric_limits<int>::max());
        priority_queue<pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>> pq;

        dist[src] = 0;
        pq.push({0, src});

        while(!pq.empty()) {
            int u = pq.top().second;
            int d = pq.top().first;
            pq.pop();

            for(auto edge : adj[u]) {
                int v = edge.dest;
                int weight = edge.delay;

                if(dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    pq.push({dist[v], v});
                }
            }
        }

        cout << "Minimum Delay from "
             << src << " to "
             << dest << " = "
             << dist[dest] << " ms" << endl;
    }
};

int main() {
    Graph g(6);

    g.addEdge(0,1,5);
    g.addEdge(0,2,10);
    g.addEdge(1,3,3);
    g.addEdge(2,3,2);
    g.addEdge(3,4,4);
    g.addEdge(4,5,6);

    g.dijkstra(0,5);

    return 0;
}
