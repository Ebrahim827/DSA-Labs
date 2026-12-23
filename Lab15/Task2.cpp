#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>
using namespace std;

// Dijkstra's Algorithm
void dijkstra(
    int V,
    vector<vector<pair<int, int>>>& adj,
    int source,
    int destination
) {
    // Initialize distance and parent arrays
    vector<long long> dist(V, LLONG_MAX);
    vector<int> parent(V, -1);

    // Min-heap: {distance, vertex}
    priority_queue<
        pair<long long, int>,
        vector<pair<long long, int>>,
        greater<pair<long long, int>>
    > pq;

    // Distance from source to itself is zero
    dist[source] = 0;

    pq.push(make_pair(0, source));

    // Dijkstra's Algorithm
    while (!pq.empty()) {

        long long d = pq.top().first;
        int u = pq.top().second;

        pq.pop();

        // Ignore outdated entries
        if (d != dist[u]) {
            continue;
        }

        // Destination reached with its shortest distance
        if (u == destination) {
            break;
        }

        // Explore neighboring vertices
        for (int i = 0; i < (int)adj[u].size(); i++) {

            int v = adj[u][i].first;
            int w = adj[u][i].second;

            // Relaxation: check for a shorter path
            if (dist[u] + w < dist[v]) {

                dist[v] = dist[u] + w;

                // Store previous vertex
                parent[v] = u;

                // Insert updated distance into min-heap
                pq.push(make_pair(dist[v], v));
            }
        }
    }

    // Check whether destination is reachable
    if (dist[destination] == LLONG_MAX) {
        cout << "\nNo route available." << endl;
        return;
    }

    // Reconstruct shortest path using parent array
    vector<int> path;

    int current = destination;

    while (current != -1) {
        path.push_back(current);
        current = parent[current];
    }

    // Reverse path to get source-to-destination order
    reverse(path.begin(), path.end());

    // Display shortest travel time
    cout << "\nShortest Travel Time: "
         << dist[destination] << " minutes" << endl;

    // Display shortest route
    cout << "Route: ";

    for (int i = 0; i < (int)path.size(); i++) {

        cout << path[i];

        if (i != (int)path.size() - 1) {
            cout << " -> ";
        }
    }

    cout << endl;
}

int main() {

    int V, E;

    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;

    if (V <= 0 || E < 0) {
        cout << "Invalid graph size." << endl;
        return 0;
    }

    // Create adjacency list
    vector<vector<pair<int, int>>> adj(V);

    cout << "Enter roads (u v travel_time):" << endl;

    // Read road connections
    for (int i = 0; i < E; i++) {

        int u, v, w;

        cin >> u >> v >> w;

        if (u < 0 || u >= V ||
            v < 0 || v >= V ||
            w < 0 || u == v) {

            cout << "Invalid road input." << endl;
            return 0;
        }

        // Undirected graph: add both directions
        adj[u].push_back(make_pair(v, w));
        adj[v].push_back(make_pair(u, w));
    }

int blockedU, blockedV;

cout << "Enter blocked road (u v), or -1 -1 for none: ";
cin >> blockedU >> blockedV;

// Remove the blocked road in both directions
if (blockedU != -1 && blockedV != -1) {

    if (blockedU < 0 || blockedU >= V ||
        blockedV < 0 || blockedV >= V ||
        blockedU == blockedV) {

        cout << "Invalid blocked road." << endl;
        return 0;
    }

    for (int i = 0; i < (int)adj[blockedU].size(); i++) {
        if (adj[blockedU][i].first == blockedV) {
            adj[blockedU].erase(adj[blockedU].begin() + i);
            break;
        }
    }

    for (int i = 0; i < (int)adj[blockedV].size(); i++) {
        if (adj[blockedV][i].first == blockedU) {
            adj[blockedV].erase(adj[blockedV].begin() + i);
            break;
        }
    }
}

int source, destination;

cout << "Enter source and destination: ";
cin >> source >> destination;

    // Validate source and destination
    if (source < 0 || source >= V ||
        destination < 0 || destination >= V) {

        cout << "Invalid source or destination." << endl;
        return 0;
    }

    // Run Dijkstra's Algorithm
    dijkstra(V, adj, source, destination);

    return 0;
}




