#include <iostream>
#include <vector>
#include <queue>
using namespace std;

// DFS traversal function
void DFS(int vertex, const vector<vector<pair<int, int>>>& adj,
         vector<bool>& visited) {

    visited[vertex] = true;
    cout << vertex << " ";

    for (auto edge : adj[vertex]) {
        int neighbor = edge.first;

        if (!visited[neighbor]) {
            DFS(neighbor, adj, visited);
        }
    }
}

// BFS traversal function
void BFS(int start, const vector<vector<pair<int, int>>>& adj, int n) {

    vector<bool> visited(n, false);
    queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {

        int vertex = q.front();
        q.pop();

        cout << vertex << " ";

        for (auto edge : adj[vertex]) {
            int neighbor = edge.first;

            if (!visited[neighbor]) {
                visited[neighbor] = true;
                q.push(neighbor);
            }
        }
    }
}

// DFS-based cycle detection for an undirected graph
bool hasCycleDFS(int vertex,
                 int parentEdge,
                 const vector<vector<pair<int, int>>>& adj,
                 vector<bool>& visited) {

    visited[vertex] = true;

    for (auto edge : adj[vertex]) {

        int neighbor = edge.first;
        int edgeID = edge.second;

        if (!visited[neighbor]) {

            if (hasCycleDFS(neighbor, edgeID, adj, visited)) {
                return true;
            }

        }
        else if (edgeID != parentEdge) {
            return true;
        }
    }

    return false;
}

// Check the entire graph, including disconnected components
bool detectCycle(const vector<vector<pair<int, int>>>& adj, int n) {

    vector<bool> visited(n, false);

    for (int i = 0; i < n; i++) {

        if (!visited[i]) {

            if (hasCycleDFS(i, -1, adj, visited)) {
                return true;
            }
        }
    }

    return false;
}

int main() {

    int N, E;

    cout << "Enter number of vertices: ";
    cin >> N;

    if (N <= 0) {
        cout << "Invalid number of vertices!" << endl;
        return 0;
    }

    cout << "Enter number of edges: ";
    cin >> E;

    if (E < 0) {
        cout << "Invalid number of edges!" << endl;
        return 0;
    }

    // Adjacency list
    // Each pair stores (neighbor, edge ID)
    vector<vector<pair<int, int>>> adj(N);

    cout << "\nEnter the edges (u v):\n";

    for (int i = 0; i < E; i++) {

        int u, v;
        cin >> u >> v;

        if (u < 0 || u >= N || v < 0 || v >= N) {
            cout << "Invalid vertex! Vertices must be between 0 and "
                 << N - 1 << "." << endl;
            return 0;
        }

        // Since the graph is undirected, add both directions
        adj[u].push_back({v, i});
        adj[v].push_back({u, i});
    }

    // Display adjacency list
    cout << "\nAdjacency List:\n";

    for (int i = 0; i < N; i++) {

        cout << i << " -> ";

        for (auto edge : adj[i]) {
            cout << edge.first << " ";
        }

        cout << endl;
    }

    // Take starting vertex
    int start;

    cout << "\nEnter starting vertex: ";
    cin >> start;

    if (start < 0 || start >= N) {
        cout << "Invalid starting vertex!" << endl;
        return 0;
    }

    // BFS traversal
    cout << "\nBFS Traversal: ";

    BFS(start, adj, N);

    cout << endl;

    // DFS traversal
    cout << "DFS Traversal: ";

    vector<bool> visited(N, false);

    DFS(start, adj, visited);

    cout << endl;

    // Cycle detection
    cout << "\nCycle Detection:\n";

    if (detectCycle(adj, N)) {
        cout << "Cycle Detected in Graph" << endl;
    }
    else {
        cout << "No Cycle Found in Graph" << endl;
    }

    return 0;
}
