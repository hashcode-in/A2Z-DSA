/*
PROBLEM: Prim's Algorithm
DIFFICULTY: Medium
COMPANIES: Amazon, Microsoft, Google, Facebook
LEETCODE: No direct problem, but used in MST applications

PROBLEM STATEMENT:
Prim's algorithm is a greedy algorithm that finds a minimum spanning tree for a weighted undirected graph. 
This means it finds a subset of the edges that forms a tree that includes every vertex, where the total weight 
of all the edges in the tree is minimized.

Given an undirected weighted graph, find the minimum spanning tree using Prim's algorithm and return the sum of its edge weights.

Example:
Input: Edges = [(0,1,4), (0,7,8), (1,2,8), (1,7,11), (2,3,7), (2,8,2), (2,5,4), (3,4,9), (3,5,14), (4,5,10), (5,6,2), (6,7,1), (6,8,6), (7,8,7)]
Output: 37
Explanation: The MST includes edges (0,1,4), (1,2,8), (2,3,7), (3,4,9), (2,8,2), (8,7,7), (7,6,1), (6,5,2), with a total weight of 37.

APPROACH & INTUITION:
Prim's algorithm works by building the MST one vertex at a time, starting from an arbitrary vertex:

1. Initialize a tree with a single vertex, chosen arbitrarily from the graph.
2. Grow the tree by one edge: of the edges that connect the tree to vertices not yet in the tree, find the minimum-weight edge, and transfer it to the tree.
3. Repeat step 2 until all vertices are in the tree.

The key data structures for Prim's algorithm are:
1. A priority queue to select the minimum weight edge
2. A visited set to keep track of vertices already in the MST
3. A way to track the MST edges and total weight

There are two common implementations of Prim's algorithm:
1. Lazy implementation: Keep all edges in the priority queue and skip those that become invalid
2. Eager implementation: Keep only one edge for each vertex (the minimum weight edge) in the priority queue

TIME COMPLEXITY: O(E log V) where E is the number of edges and V is the number of vertices
SPACE COMPLEXITY: O(V + E) for the priority queue and visited array

SDE II INTERVIEW FOCUS:
- Understanding the greedy nature of Prim's algorithm
- Comparison with Kruskal's algorithm
- Efficient implementation using priority queue
- Handling disconnected components
*/

#include <bits/stdc++.h>
using namespace std;

class PrimsAlgorithm {
public:
    struct Edge {
        int src, dest, weight;
        
        Edge(int s, int d, int w) : src(s), dest(d), weight(w) {}
        
        bool operator<(const Edge& other) const {
            return weight < other.weight;
        }
    };
    
    // APPROACH 1: Lazy Prim's Algorithm Implementation
    static pair<int, vector<Edge>> lazyPrimMST(int V, vector<vector<pair<int, int>>>& adj) {
        // Priority queue for selecting minimum weight edge
        // {weight, {src, dest}}
        priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<>> pq;
        
        // Start with vertex 0
        int src = 0;
        
        // Keep track of vertices in MST
        vector<bool> inMST(V, false);
        
        // Result: sum of weights and edges in the MST
        int mstWeight = 0;
        vector<Edge> mstEdges;
        
        // Add all edges from src to priority queue
        for (const auto& [dest, weight] : adj[src]) {
            pq.push({weight, {src, dest}});
        }
        inMST[src] = true;
        
        // Process edges until we have V-1 edges in MST or priority queue is empty
        while (!pq.empty() && mstEdges.size() < V - 1) {
            // Extract the minimum weight edge
            auto [weight, edge] = pq.top();
            pq.pop();
            
            int u = edge.first;
            int v = edge.second;
            
            // Skip if both endpoints are already in MST
            if (inMST[v]) {
                continue;
            }
            
            // Include this edge in MST
            mstWeight += weight;
            mstEdges.push_back({u, v, weight});
            inMST[v] = true;
            
            // Add all edges from newly added vertex
            for (const auto& [dest, w] : adj[v]) {
                if (!inMST[dest]) {
                    pq.push({w, {v, dest}});
                }
            }
        }
        
        // Check if we have a valid MST (should have V-1 edges)
        if (mstEdges.size() != V - 1) {
            // Graph is not connected, no valid MST
            return {-1, {}};
        }
        
        return {mstWeight, mstEdges};
    }
    
    // APPROACH 2: Eager Prim's Algorithm Implementation
    static pair<int, vector<Edge>> eagerPrimMST(int V, vector<vector<pair<int, int>>>& adj) {
        // Priority queue for selecting minimum weight edge to each vertex
        // {weight, dest}
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
        
        // Start with vertex 0
        int src = 0;
        
        // Keep track of vertices in MST
        vector<bool> inMST(V, false);
        
        // Keep track of minimum weight edge to each vertex
        vector<int> key(V, INT_MAX);
        
        // Keep track of parent of each vertex in MST
        vector<int> parent(V, -1);
        
        // Set key of source vertex to 0
        key[src] = 0;
        
        // Add source to priority queue
        pq.push({0, src});
        
        // Process vertices until priority queue is empty
        while (!pq.empty()) {
            // Extract the vertex with minimum key
            auto [weight, u] = pq.top();
            pq.pop();
            
            // Skip if vertex is already in MST
            if (inMST[u]) {
                continue;
            }
            
            // Include this vertex in MST
            inMST[u] = true;
            
            // Process all adjacent vertices
            for (const auto& [v, w] : adj[u]) {
                // If v is not in MST and weight of edge (u,v) is smaller than current key of v
                if (!inMST[v] && w < key[v]) {
                    // Update key and parent
                    key[v] = w;
                    parent[v] = u;
                    
                    // Add to priority queue
                    pq.push({key[v], v});
                }
            }
        }
        
        // Construct MST from parent array
        int mstWeight = 0;
        vector<Edge> mstEdges;
        
        for (int i = 1; i < V; i++) {
            if (parent[i] == -1) {
                // Graph is not connected, no valid MST
                return {-1, {}};
            }
            
            mstWeight += key[i];
            mstEdges.push_back({parent[i], i, key[i]});
        }
        
        return {mstWeight, mstEdges};
    }
    
    // APPROACH 3: Prim's Algorithm with Adjacency Matrix
    static pair<int, vector<Edge>> primMSTMatrix(int V, vector<vector<int>>& graph) {
        // Keep track of vertices in MST
        vector<bool> inMST(V, false);
        
        // Key values used to pick minimum weight edge
        vector<int> key(V, INT_MAX);
        
        // Parent array to store MST
        vector<int> parent(V, -1);
        
        // Start with first vertex
        key[0] = 0;
        
        // MST will have V-1 edges
        for (int count = 0; count < V - 1; count++) {
            // Pick the minimum key vertex not yet included in MST
            int u = -1;
            int minKey = INT_MAX;
            
            for (int v = 0; v < V; v++) {
                if (!inMST[v] && key[v] < minKey) {
                    minKey = key[v];
                    u = v;
                }
            }
            
            // If no vertex was found, graph is not connected
            if (u == -1) {
                return {-1, {}};
            }
            
            // Add the picked vertex to the MST
            inMST[u] = true;
            
            // Update key values of adjacent vertices
            for (int v = 0; v < V; v++) {
                // graph[u][v] is non-zero only for adjacent vertices
                // Update key only if v is not in MST and weight of edge (u,v) is smaller than current key of v
                if (graph[u][v] != 0 && !inMST[v] && graph[u][v] < key[v]) {
                    parent[v] = u;
                    key[v] = graph[u][v];
                }
            }
        }
        
        // Construct MST from parent array
        int mstWeight = 0;
        vector<Edge> mstEdges;
        
        for (int i = 1; i < V; i++) {
            if (parent[i] == -1) {
                // Graph is not connected, no valid MST
                return {-1, {}};
            }
            
            mstWeight += key[i];
            mstEdges.push_back({parent[i], i, key[i]});
        }
        
        return {mstWeight, mstEdges};
    }
    
    // VARIATION 1: Find MST with a specific starting vertex
    static pair<int, vector<Edge>> primMSTWithStart(int V, vector<vector<pair<int, int>>>& adj, int startVertex) {
        // Priority queue for selecting minimum weight edge
        // {weight, {src, dest}}
        priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<>> pq;
        
        // Start with the specified vertex
        int src = startVertex;
        
        // Keep track of vertices in MST
        vector<bool> inMST(V, false);
        
        // Result: sum of weights and edges in the MST
        int mstWeight = 0;
        vector<Edge> mstEdges;
        
        // Add all edges from src to priority queue
        for (const auto& [dest, weight] : adj[src]) {
            pq.push({weight, {src, dest}});
        }
        inMST[src] = true;
        
        // Process edges until we have V-1 edges in MST or priority queue is empty
        while (!pq.empty() && mstEdges.size() < V - 1) {
            // Extract the minimum weight edge
            auto [weight, edge] = pq.top();
            pq.pop();
            
            int u = edge.first;
            int v = edge.second;
            
            // Skip if both endpoints are already in MST
            if (inMST[v]) {
                continue;
            }
            
            // Include this edge in MST
            mstWeight += weight;
            mstEdges.push_back({u, v, weight});
            inMST[v] = true;
            
            // Add all edges from newly added vertex
            for (const auto& [dest, w] : adj[v]) {
                if (!inMST[dest]) {
                    pq.push({w, {v, dest}});
                }
            }
        }
        
        // Check if we have a valid MST (should have V-1 edges)
        if (mstEdges.size() != V - 1) {
            // Graph is not connected, no valid MST
            return {-1, {}};
        }
        
        return {mstWeight, mstEdges};
    }
    
    // VARIATION 2: Maximum Spanning Tree using Prim's Algorithm
    static pair<int, vector<Edge>> maximumSpanningTreePrim(int V, vector<vector<pair<int, int>>>& adj) {
        // Priority queue for selecting maximum weight edge (using negative weights)
        // {-weight, {src, dest}}
        priority_queue<pair<int, pair<int, int>>> pq;
        
        // Start with vertex 0
        int src = 0;
        
        // Keep track of vertices in MST
        vector<bool> inMST(V, false);
        
        // Result: sum of weights and edges in the MST
        int mstWeight = 0;
        vector<Edge> mstEdges;
        
        // Add all edges from src to priority queue with negated weights
        for (const auto& [dest, weight] : adj[src]) {
            pq.push({weight, {src, dest}});
        }
        inMST[src] = true;
        
        // Process edges until we have V-1 edges in MST or priority queue is empty
        while (!pq.empty() && mstEdges.size() < V - 1) {
            // Extract the maximum weight edge
            auto [weight, edge] = pq.top();
            pq.pop();
            
            int u = edge.first;
            int v = edge.second;
            
            // Skip if both endpoints are already in MST
            if (inMST[v]) {
                continue;
            }
            
            // Include this edge in MST
            mstWeight += weight;
            mstEdges.push_back({u, v, weight});
            inMST[v] = true;
            
            // Add all edges from newly added vertex
            for (const auto& [dest, w] : adj[v]) {
                if (!inMST[dest]) {
                    pq.push({w, {v, dest}});
                }
            }
        }
        
        // Check if we have a valid MST (should have V-1 edges)
        if (mstEdges.size() != V - 1) {
            // Graph is not connected, no valid MST
            return {-1, {}};
        }
        
        return {mstWeight, mstEdges};
    }
    
    // Helper function: Convert edge list to adjacency list
    static vector<vector<pair<int, int>>> edgesToAdjList(int V, const vector<Edge>& edges) {
        vector<vector<pair<int, int>>> adj(V);
        
        for (const Edge& edge : edges) {
            int u = edge.src;
            int v = edge.dest;
            int w = edge.weight;
            
            // For undirected graph, add edges in both directions
            adj[u].push_back({v, w});
            adj[v].push_back({u, w});
        }
        
        return adj;
    }
    
    // Helper function: Convert edge list to adjacency matrix
    static vector<vector<int>> edgesToAdjMatrix(int V, const vector<Edge>& edges) {
        vector<vector<int>> adj(V, vector<int>(V, 0));
        
        for (const Edge& edge : edges) {
            int u = edge.src;
            int v = edge.dest;
            int w = edge.weight;
            
            // For undirected graph, add edges in both directions
            adj[u][v] = w;
            adj[v][u] = w;
        }
        
        return adj;
    }
};

// Test cases
int main() {
    cout << "=== PRIM'S ALGORITHM ===\n\n";
    
    // Test Case 1: Basic example
    cout << "Test Case 1: Basic example\n";
    vector<PrimsAlgorithm::Edge> edges1 = {
        {0, 1, 4}, {0, 7, 8}, {1, 2, 8}, {1, 7, 11}, {2, 3, 7}, {2, 8, 2},
        {2, 5, 4}, {3, 4, 9}, {3, 5, 14}, {4, 5, 10}, {5, 6, 2}, {6, 7, 1},
        {6, 8, 6}, {7, 8, 7}
    };
    int V1 = 9;
    
    cout << "Graph with " << V1 << " vertices and " << edges1.size() << " edges\n";
    
    // Convert to adjacency list
    auto adj1 = PrimsAlgorithm::edgesToAdjList(V1, edges1);
    
    // Find MST using lazy Prim's algorithm
    auto [weight1_lazy, mstEdges1_lazy] = PrimsAlgorithm::lazyPrimMST(V1, adj1);
    
    cout << "MST using Lazy Prim's algorithm:\n";
    if (weight1_lazy == -1) {
        cout << "No MST exists (graph is not connected)\n";
    } else {
        cout << "Total weight: " << weight1_lazy << endl;
        cout << "Edges in MST:\n";
        for (const auto& edge : mstEdges1_lazy) {
            cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
        }
    }
    
    // Find MST using eager Prim's algorithm
    auto [weight1_eager, mstEdges1_eager] = PrimsAlgorithm::eagerPrimMST(V1, adj1);
    
    cout << "\nMST using Eager Prim's algorithm:\n";
    if (weight1_eager == -1) {
        cout << "No MST exists (graph is not connected)\n";
    } else {
        cout << "Total weight: " << weight1_eager << endl;
        cout << "Edges in MST:\n";
        for (const auto& edge : mstEdges1_eager) {
            cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
        }
    }
    
    // Convert to adjacency matrix
    auto matrix1 = PrimsAlgorithm::edgesToAdjMatrix(V1, edges1);
    
    // Find MST using Prim's algorithm with adjacency matrix
    auto [weight1_matrix, mstEdges1_matrix] = PrimsAlgorithm::primMSTMatrix(V1, matrix1);
    
    cout << "\nMST using Prim's algorithm with adjacency matrix:\n";
    if (weight1_matrix == -1) {
        cout << "No MST exists (graph is not connected)\n";
    } else {
        cout << "Total weight: " << weight1_matrix << endl;
        cout << "Edges in MST:\n";
        for (const auto& edge : mstEdges1_matrix) {
            cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
        }
    }
    
    // Test Case 2: MST with specific starting vertex
    cout << "\nTest Case 2: MST with specific starting vertex\n";
    int startVertex2 = 3;
    
    auto [weight2, mstEdges2] = PrimsAlgorithm::primMSTWithStart(V1, adj1, startVertex2);
    
    cout << "MST starting from vertex " << startVertex2 << ":\n";
    if (weight2 == -1) {
        cout << "No MST exists (graph is not connected)\n";
    } else {
        cout << "Total weight: " << weight2 << endl;
        cout << "Edges in MST:\n";
        for (const auto& edge : mstEdges2) {
            cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
        }
    }
    
    // Test Case 3: Maximum Spanning Tree
    cout << "\nTest Case 3: Maximum Spanning Tree\n";
    
    auto [maxWeight3, maxEdges3] = PrimsAlgorithm::maximumSpanningTreePrim(V1, adj1);
    
    cout << "Maximum Spanning Tree:\n";
    if (maxWeight3 == -1) {
        cout << "No spanning tree exists\n";
    } else {
        cout << "Total weight: " << maxWeight3 << endl;
        cout << "Edges in Maximum Spanning Tree:\n";
        for (const auto& edge : maxEdges3) {
            cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
        }
    }
    
    // Test Case 4: Disconnected graph
    cout << "\nTest Case 4: Disconnected graph\n";
    vector<PrimsAlgorithm::Edge> edges4 = {
        {0, 1, 4}, {0, 2, 3}, 
        {3, 4, 6}, {4, 5, 2} // Disconnected component
    };
    int V4 = 6;
    
    cout << "Graph with " << V4 << " vertices and " << edges4.size() << " edges\n";
    
    // Convert to adjacency list
    auto adj4 = PrimsAlgorithm::edgesToAdjList(V4, edges4);
    
    // Find MST using Prim's algorithm
    auto [weight4, mstEdges4] = PrimsAlgorithm::lazyPrimMST(V4, adj4);
    
    cout << "MST using Prim's algorithm:\n";
    if (weight4 == -1) {
        cout << "No MST exists (graph is not connected)\n";
    } else {
        cout << "Total weight: " << weight4 << endl;
    }
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Algorithm Comparison:
   - Prim's vs Kruskal's algorithm: When to use each
   - Lazy vs Eager implementation of Prim's algorithm
   - Advantages of using adjacency list vs adjacency matrix

2. Implementation Details:
   - Priority queue usage for efficient edge selection
   - Handling of visited vertices
   - Edge insertion order and its impact on the MST

3. Edge Cases:
   - Disconnected graphs (no spanning tree exists)
   - Multiple edges with the same weight (how Prim's handles ties)
   - Starting from different vertices (should yield the same MST weight)

4. Optimizations:
   - Using a Fibonacci heap for improved theoretical performance
   - Early termination if we know the structure of the graph
   - Specialized data structures for dense graphs

5. Applications:
   - Network design and optimization
   - Approximation algorithms for other problems
   - Clustering algorithms
   - Image segmentation

COMMON MISTAKES TO AVOID:
1. Not handling disconnected components correctly
2. Using the wrong priority queue ordering (min heap vs max heap)
3. Incorrect initialization of key values
4. Not checking if a vertex is already in MST before processing
5. Forgetting to update the priority queue when a better edge is found

RELATED PROBLEMS:
1. Minimum Spanning Tree
2. Kruskal's Algorithm
3. Maximum Spanning Tree
4. Single-Source Shortest Path (Dijkstra's Algorithm)
5. Network Flow Problems
*/
