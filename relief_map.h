#ifndef relief_map_h
#define relief_map_h

#include <iostream>
#include <string>
using namespace std;

struct edge_node {
    int to;
    int weight;
    edge_node *next;
};

class relief_map {
private:
    static const int node_count = 12;
    string names[node_count];
    edge_node *adj[node_count];

    void add_directed(int u, int v, int w) {
        edge_node *curr = adj[u];
        while (curr != nullptr) {
            if (curr->to == v) {
                curr->weight = w;
                return;
            }
            curr = curr->next;
        }
        adj[u] = new edge_node{v, w, adj[u]};
    }

public:
    relief_map() {
        names[0] = "relief_base";
        names[1] = "camp_alpha";
        names[2] = "camp_bravo";
        names[3] = "camp_charlie";
        names[4] = "camp_delta";
        names[5] = "camp_echo";
        names[6] = "camp_foxtrot";
        names[7] = "camp_golf";
        names[8] = "camp_hotel";
        names[9] = "camp_india";
        names[10] = "camp_juliet";
        names[11] = "camp_kilo";

        for (int i = 0; i < node_count; i++) {
            adj[i] = nullptr;
        }

        add_route(0, 1, 4);
        add_route(0, 2, 10);
        add_route(0, 3, 6);
        add_route(1, 2, 3);
        add_route(1, 4, 5);
        add_route(2, 5, 4);
        add_route(3, 5, 7);
        add_route(3, 6, 3);
        add_route(4, 5, 2);
        add_route(4, 7, 6);
        add_route(5, 8, 5);
        add_route(6, 8, 8);
        add_route(6, 9, 4);
        add_route(7, 10, 3);
        add_route(8, 10, 4);
        add_route(8, 11, 6);
        add_route(9, 11, 5);
        add_route(10, 11, 2);
    }

    ~relief_map() {
        for (int i = 0; i < node_count; i++) {
            edge_node *curr = adj[i];
            while (curr != nullptr) {
                edge_node *temp = curr;
                curr = curr->next;
                delete temp;
            }
        }
    }

    void add_route(int u, int v, int w) {
        if (u < 0 || u >= node_count || v < 0 || v >= node_count || u == v || w <= 0) {
            return;
        }
        add_directed(u, v, w);
        add_directed(v, u, w);
    }

    void display_locations() {
        cout << "\n--- disaster zone map locations ---\n";
        for (int i = 0; i < node_count; i++) {
            cout << i << ". " << names[i] << "\n";
        }
    }

    void display_routes() {
        cout << "\n--- flight corridor adjacency list ---\n";
        for (int i = 0; i < node_count; i++) {
            cout << i << " (" << names[i] << ") -> ";
            edge_node *curr = adj[i];
            while (curr != nullptr) {
                cout << names[curr->to] << "(" << curr->weight << "km)";
                if (curr->next != nullptr) cout << ", ";
                curr = curr->next;
            }
            cout << "\n";
        }
    }

    void shortest_path_dijkstra(int start, int dest) {
        if (start < 0 || start >= node_count || dest < 0 || dest >= node_count) {
            cout << "invalid location index.\n";
            return;
        }

        int inf = 1000000;
        int dist[node_count];
        int parent[node_count];
        bool visited[node_count];

        for (int i = 0; i < node_count; i++) {
            dist[i] = inf;
            parent[i] = -1;
            visited[i] = false;
        }
        dist[start] = 0;

        for (int step = 0; step < node_count; step++) {
            int u = -1;
            for (int i = 0; i < node_count; i++) {
                if (!visited[i] && (u == -1 || dist[i] < dist[u])) {
                    u = i;
                }
            }
            if (u == -1 || dist[u] == inf) break;
            visited[u] = true;

            edge_node *e = adj[u];
            while (e != nullptr) {
                if (!visited[e->to] && dist[u] + e->weight < dist[e->to]) {
                    dist[e->to] = dist[u] + e->weight;
                    parent[e->to] = u;
                }
                e = e->next;
            }
        }

        if (dist[dest] == inf) {
            cout << "no flight corridor found.\n";
            return;
        }

        int path[node_count];
        int len = 0;
        for (int cur = dest; cur != -1; cur = parent[cur]) {
            path[len++] = cur;
        }

        cout << "\n--- shortest distance route (dijkstra) ---\n";
        for (int i = len - 1; i >= 0; i--) {
            cout << names[path[i]];
            if (i > 0) cout << " -> ";
        }
        cout << "\ntotal distance: " << dist[dest] << " km\n";
    }

    void fewest_stops_bfs(int start, int dest) {
        if (start < 0 || start >= node_count || dest < 0 || dest >= node_count) {
            cout << "invalid location index.\n";
            return;
        }

        bool visited[node_count];
        int parent[node_count];
        int q[node_count];
        int front = 0;
        int rear = 0;

        for (int i = 0; i < node_count; i++) {
            visited[i] = false;
            parent[i] = -1;
        }

        visited[start] = true;
        q[rear++] = start;

        while (front < rear) {
            int u = q[front++];
            if (u == dest) break;

            edge_node *e = adj[u];
            while (e != nullptr) {
                if (!visited[e->to]) {
                    visited[e->to] = true;
                    parent[e->to] = u;
                    q[rear++] = e->to;
                }
                e = e->next;
            }
        }

        if (!visited[dest]) {
            cout << "no flight path found.\n";
            return;
        }

        int path[node_count];
        int len = 0;
        for (int cur = dest; cur != -1; cur = parent[cur]) {
            path[len++] = cur;
        }

        cout << "\n--- fewest stops route (bfs) ---\n";
        for (int i = len - 1; i >= 0; i--) {
            cout << names[path[i]];
            if (i > 0) cout << " -> ";
        }
        cout << "\ntotal hops: " << (len - 1) << "\n";
    }
};

#endif