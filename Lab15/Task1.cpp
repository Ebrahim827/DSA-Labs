#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <numeric>
#include <climits>
using namespace std;

// Structure to represent an edge
struct Edge {
    int u, v, weight;
};

// Disjoint Set Union (DSU)
class DSU {
    vector<int> parent, rank;

public:
    DSU(int n) {
        parent.resize(n);
        rank.resize(n, 0);

        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }

        return parent[x];
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);

        // Same set means adding this edge creates a cycle
        if (a == b) {
            return false;
        }

        // Union by rank
        if (rank[a] < rank[b]) {
            swap(a, b);
        }

        parent[b] = a;

        if (rank[a] == rank[b]) {
            rank[a]++;
        }

        return true;
    }
};

// Prim's Algorithm
pair<vector<Edge>, int> prim(
    int V,
    const vector<vector<pair<int, int>>>& adj
) {
    vector<bool> visited(V, false);
    vector<int> parent(V, -1);
    vector<int> key(V, INT_MAX);

    // Min-heap: {weight, vertex}
    priority_queue<
        pair<int, int>,
        vector<pair<int, int>>,
        greater<pair<int, int>>
    > pq;

    vector<Edge> mst;
    int totalCost = 0;

    key[0] = 0;
    pq.push(make_pair(0, 0));

    while (!pq.empty()) {
        int weight = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (visited[u] || weight != key[u]) {
            continue;
        }

        visited[u] = true;

        // Add selected edge to MST
        if (parent[u] != -1) {
            Edge e;
            e.u = parent[u];
            e.v = u;
            e.weight = weight;

            mst.push_back(e);
            totalCost += weight;
        }

        // Explore adjacent vertices
        for (int i = 0; i < (int)adj[u].size(); i++) {
            int v = adj[u][i].first;
            int w = adj[u][i].second;

            if (!visited[v] && w < key[v]) {
                key[v] = w;
                parent[v] = u;

                pq.push(make_pair(w, v));
            }
        }
    }

    return make_pair(mst, totalCost);
}

// Kruskal's Algorithm
pair<vector<Edge>, int> kruskal(
    int V,
    vector<Edge> edges
) {
    // Sort edges by increasing weight
    sort(edges.begin(), edges.end(),
        [](const Edge& a, const Edge& b) {
            return a.weight < b.weight;
        }
    );

    DSU dsu(V);

    vector<Edge> mst;
    int totalCost = 0;

    for (int i = 0; i < (int)edges.size(); i++) {
        Edge e = edges[i];

        // Select edge only if it doesn't create a cycle
        if (dsu.unite(e.u, e.v)) {
            mst.push_back(e);
            totalCost += e.weight;

            if ((int)mst.size() == V - 1) {
                break;
            }
        }
    }

    return make_pair(mst, totalCost);
}

// Compare edge sets irrespective of direction or order
vector<pair<int, int>> getEdgeSet(
    const vector<Edge>& edges
) {
    vector<pair<int, int>> result;

    for (int i = 0; i < (int)edges.size(); i++) {
        int u = min(edges[i].u, edges[i].v);
        int v = max(edges[i].u, edges[i].v);

        result.push_back(make_pair(u, v));
    }

    sort(result.begin(), result.end());

    return result;
}

// Display MST edges and total cost
void printMST(
    const vector<Edge>& mst,
    int cost
) {
    for (int i = 0; i < (int)mst.size(); i++) {
        cout << mst[i].u << " - " << mst[i].v
             << " (Weight: " << mst[i].weight << ")" << endl;
    }

    cout << "Total MST Cost: " << cost << endl;
}

int main() {
    int V, E;

    cout << "Enter number of vertices and edges: ";
    cin >> V >> E;

    if (V <= 0 || E < 0) {
        cout << "Invalid graph size." << endl;
        return 0;
    }

    vector<vector<pair<int, int>>> adj(V);
    vector<Edge> edges;

    cout << "Enter edges (u v weight):" << endl;

    for (int i = 0; i < E; i++) {
        int u, v, w;
        cin >> u >> v >> w;

        if (u < 0 || u >= V || v < 0 || v >= V ||
            w < 0 || u == v) {
            cout << "Invalid edge input." << endl;
            return 0;
        }

        // Undirected adjacency list
        adj[u].push_back(make_pair(v, w));
        adj[v].push_back(make_pair(u, w));

        Edge e;
        e.u = u;
        e.v = v;
        e.weight = w;

        edges.push_back(e);
    }

    // Run Prim's Algorithm
    pair<vector<Edge>, int> primResult = prim(V, adj);

    vector<Edge> primMST = primResult.first;
    int primCost = primResult.second;

    // Run Kruskal's Algorithm
    pair<vector<Edge>, int> kruskalResult =
        kruskal(V, edges);

    vector<Edge> kruskalMST = kruskalResult.first;
    int kruskalCost = kruskalResult.second;

    // Check whether both algorithms produced complete MSTs
    if ((int)primMST.size() != V - 1 ||
        (int)kruskalMST.size() != V - 1) {
        cout << "\nGraph is disconnected. MST cannot be formed."
             << endl;
        return 0;
    }

    cout << "\n========== PRIM'S ALGORITHM ==========" << endl;
    printMST(primMST, primCost);

    cout << "\n========== KRUSKAL'S ALGORITHM ==========" << endl;
    printMST(kruskalMST, kruskalCost);

    cout << "\n========== COMPARISON ==========" << endl;

    if (primCost == kruskalCost) {
        cout << "MST costs are the same." << endl;
    }
    else {
        cout << "MST costs are different." << endl;
    }

    if (getEdgeSet(primMST) == getEdgeSet(kruskalMST)) {
        cout << "Edge sets are identical." << endl;
    }
    else {
        cout << "Edge sets are different." << endl;
    }

    return 0;
}
