/*
PROBLEM: Bellman-Ford Algorithm
DIFFICULTY: Hard
COMPANIES: Amazon, Microsoft, Google, Facebook
LEETCODE: No direct problem, but used in LeetCode 787 (Cheapest Flights Within K Stops)

PROBLEM STATEMENT:
The Bellman-Ford algorithm is a classic algorithm used to find the shortest path from a source vertex to all other vertices in a weighted graph. Unlike Dijkstra's algorithm, Bellman-Ford can handle graphs with negative weight edges. The algorithm also detects negative weight cycles in the graph.

Given a graph with V vertices and E edges, and a source vertex, find the shortest path from the source vertex to all other vertices. If there is a negative weight cycle that is reachable from the source vertex, report it.

Example:
Input: 5 vertices, 8 edges: [(0,1,5), (0,2,8), (1,2,9), (1,3,2), (2,3,6), (3,2,-4), (3,4,7), (4,0,2)], source = 0
Output: Shortest distances: [0, 5, 5, 7, 14]
Explanation: The shortest path from 0 to 2 is 0->1->3->2 with a distance of 5+2+(-4) = 3, but this will be detected as a negative cycle because we can keep going around 2->3->2 to reduce the distance indefinitely.

APPROACH & INTUITION:
The Bellman-Ford algorithm is based on the principle of relaxation:
1. Initialize distances from the source to all vertices as infinite and distance to the source itself as 0.
2. Relax all edges V-1 times, where V is the number of vertices. For each edge (u, v) with weight w, if dist[u] + w < dist[v], then update dist[v] = dist[u] + w.
3. Check for negative-weight cycles. For each edge (u, v) with weight w, if dist[u] + w < dist[v], then the graph contains a negative-weight cycle reachable from the source.

The key insights:
1. It takes at most V-1 iterations to find the shortest path in a graph without negative cycles (one iteration per vertex).
2. If after V-1 iterations, we can still relax an edge, then a negative cycle exists.
3. We can use an additional iteration to detect which vertices are affected by negative cycles.

TIME COMPLEXITY: O(V*E) where V is the number of vertices and E is the number of edges
SPACE COMPLEXITY: O(V) for the distance array

SDE II INTERVIEW FOCUS:
- Understanding the difference between Bellman-Ford and Dijkstra's algorithm
- Handling negative weight edges and detecting negative cycles
- Implementation details and optimizations
- Applications in real-world scenarios (e.g., currency exchange, routing protocols)

VARIATIONS:
1. Detect and report all negative cycles in a graph
2. Find shortest path with exactly k edges
3. SPFA (Shortest Path Faster Algorithm) - an optimization of Bellman-Ford
*/

#include <bits/stdc++.h>
using namespace std;

class BellmanFord {
public:
    // Edge structure to represent graph edges
    struct Edge {
        int src, dest, weight;
        
        Edge(int s, int d, int w) : src(s), dest(d), weight(w) {}
    };
    
    // APPROACH 1: Basic Bellman-Ford Algorithm
    static pair<vector<int>, bool> bellmanFord(int V, vector<Edge>& edges, int src) {
        // Initialize distances from src to all other vertices as INFINITE
        vector<int> dist(V, INT_MAX);
        dist[src] = 0; // Distance from src to itself is 0
        
        // Relax all edges V-1 times
        for (int i = 0; i < V-1; i++) {
            for (const Edge& edge : edges) {
                int u = edge.src;
                int v = edge.dest;
                int weight = edge.weight;
                
                // If we can relax the edge (u, v)
                if (dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                }
            }
        }
        
        // Check for negative-weight cycles
        bool hasNegativeCycle = false;
        for (const Edge& edge : edges) {
            int u = edge.src;
            int v = edge.dest;
            int weight = edge.weight;
            
            // If we can still relax the edge (u, v), then we have a negative cycle
            if (dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
                hasNegativeCycle = true;
                break;
            }
        }
        
        return {dist, hasNegativeCycle};
    }
    
    // APPROACH 2: Bellman-Ford with Path Reconstruction
    static tuple<vector<int>, vector<int>, bool> bellmanFordWithPath(int V, vector<Edge>& edges, int src) {
        // Initialize distances from src to all other vertices as INFINITE
        vector<int> dist(V, INT_MAX);
        dist[src] = 0; // Distance from src to itself is 0
        
        // Parent array to reconstruct the shortest path
        vector<int> parent(V, -1);
        
        // Relax all edges V-1 times
        for (int i = 0; i < V-1; i++) {
            for (const Edge& edge : edges) {
                int u = edge.src;
                int v = edge.dest;
                int weight = edge.weight;
                
                // If we can relax the edge (u, v)
                if (dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    parent[v] = u; // Update parent for path reconstruction
                }
            }
        }
        
        // Check for negative-weight cycles
        bool hasNegativeCycle = false;
        for (const Edge& edge : edges) {
            int u = edge.src;
            int v = edge.dest;
            int weight = edge.weight;
            
            // If we can still relax the edge (u, v), then we have a negative cycle
            if (dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
                hasNegativeCycle = true;
                break;
            }
        }
        
        return {dist, parent, hasNegativeCycle};
    }
    
    // Function to reconstruct the path from source to destination
    static vector<int> reconstructPath(const vector<int>& parent, int dest) {
        vector<int> path;
        
        // If destination is unreachable
        if (parent[dest] == -1) {
            return path;
        }
        
        // Reconstruct the path from destination to source
        for (int at = dest; at != -1; at = parent[at]) {
            path.push_back(at);
        }
        
        // Reverse to get the path from source to destination
        reverse(path.begin(), path.end());
        return path;
    }
    
    // APPROACH 3: Detect and identify all nodes affected by negative cycles
    static tuple<vector<int>, vector<bool>, bool> bellmanFordDetectNegativeCycleNodes(int V, vector<Edge>& edges, int src) {
        // Initialize distances from src to all other vertices as INFINITE
        vector<int> dist(V, INT_MAX);
        dist[src] = 0; // Distance from src to itself is 0
        
        // Relax all edges V-1 times
        for (int i = 0; i < V-1; i++) {
            for (const Edge& edge : edges) {
                int u = edge.src;
                int v = edge.dest;
                int weight = edge.weight;
                
                // If we can relax the edge (u, v)
                if (dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                }
            }
        }
        
        // Check for negative-weight cycles and mark affected nodes
        vector<bool> inNegativeCycle(V, false);
        bool hasNegativeCycle = false;
        
        // Run for V more iterations to detect all affected nodes
        for (int i = 0; i < V; i++) {
            for (const Edge& edge : edges) {
                int u = edge.src;
                int v = edge.dest;
                int weight = edge.weight;
                
                // If we can still relax the edge (u, v), mark the destination as affected
                if (dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    inNegativeCycle[v] = true;
                    hasNegativeCycle = true;
                    
                    // If the source was already marked, mark the destination too
                    if (inNegativeCycle[u]) {
                        inNegativeCycle[v] = true;
                    }
                }
            }
        }
        
        return {dist, inNegativeCycle, hasNegativeCycle};
    }
    
    // VARIATION 1: Find and report all negative cycles
    static vector<vector<int>> findAllNegativeCycles(int V, vector<Edge>& edges) {
        vector<vector<int>> negativeCycles;
        
        // For each vertex as a potential starting point
        for (int start = 0; start < V; start++) {
            // Initialize distances from start to all other vertices as 0
            vector<int> dist(V, 0);
            
            // Parent array to reconstruct the cycle
            vector<int> parent(V, -1);
            
            // Relax all edges V-1 times
            for (int i = 0; i < V-1; i++) {
                for (const Edge& edge : edges) {
                    int u = edge.src;
                    int v = edge.dest;
                    int weight = edge.weight;
                    
                    // If we can relax the edge (u, v)
                    if (dist[u] + weight < dist[v]) {
                        dist[v] = dist[u] + weight;
                        parent[v] = u;
                    }
                }
            }
            
            // Check for negative-weight cycles
            for (const Edge& edge : edges) {
                int u = edge.src;
                int v = edge.dest;
                int weight = edge.weight;
                
                // If we can still relax the edge (u, v), then we have a negative cycle
                if (dist[u] + weight < dist[v]) {
                    // Find a vertex in the cycle
                    int cycleVertex = v;
                    
                    // Go back V steps to ensure we're in the cycle
                    for (int i = 0; i < V; i++) {
                        cycleVertex = parent[cycleVertex];
                    }
                    
                    // Reconstruct the cycle
                    vector<int> cycle;
                    int current = cycleVertex;
                    do {
                        cycle.push_back(current);
                        current = parent[current];
                    } while (current != cycleVertex);
                    
                    // Add the cycle to our list if it's not already there
                    reverse(cycle.begin(), cycle.end());
                    if (find(negativeCycles.begin(), negativeCycles.end(), cycle) == negativeCycles.end()) {
                        negativeCycles.push_back(cycle);
                    }
                    
                    break;
                }
            }
        }
        
        return negativeCycles;
    }
    
    // VARIATION 2: Find shortest path with exactly k edges
    static vector<int> shortestPathWithKEdges(int V, vector<Edge>& edges, int src, int k) {
        // dp[i][j] = shortest path from src to j using exactly i edges
        vector<vector<int>> dp(k + 1, vector<int>(V, INT_MAX));
        dp[0][src] = 0; // Distance from src to itself with 0 edges is 0
        
        // Build up the dp table
        for (int i = 1; i <= k; i++) {
            for (const Edge& edge : edges) {
                int u = edge.src;
                int v = edge.dest;
                int weight = edge.weight;
                
                // If we can use exactly i-1 edges to reach u and then use edge (u, v)
                if (dp[i-1][u] != INT_MAX) {
                    dp[i][v] = min(dp[i][v], dp[i-1][u] + weight);
                }
            }
        }
        
        return dp[k]; // Return distances using exactly k edges
    }
    
    // VARIATION 3: SPFA (Shortest Path Faster Algorithm)
    static pair<vector<int>, bool> spfa(int V, vector<vector<pair<int, int>>>& adj, int src) {
        // Initialize distances from src to all other vertices as INFINITE
        vector<int> dist(V, INT_MAX);
        dist[src] = 0; // Distance from src to itself is 0
        
        // Keep track of vertices in the queue
        vector<bool> inQueue(V, false);
        
        // Keep track of number of times a vertex is processed
        vector<int> count(V, 0);
        
        // Queue for processing
        queue<int> q;
        q.push(src);
        inQueue[src] = true;
        
        // Process vertices
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            inQueue[u] = false;
            
            // Relax all edges from u
            for (const auto& [v, weight] : adj[u]) {
                // If we can relax the edge (u, v)
                if (dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    
                    // If v is not in queue, add it
                    if (!inQueue[v]) {
                        q.push(v);
                        inQueue[v] = true;
                        count[v]++;
                        
                        // If v is processed more than V times, we have a negative cycle
                        if (count[v] > V) {
                            return {dist, true}; // Negative cycle detected
                        }
                    }
                }
            }
        }
        
        return {dist, false}; // No negative cycle
    }
};

// Test cases
int main() {
    cout << "=== BELLMAN-FORD ALGORITHM ===\n\n";
    
    // Test Case 1: Basic graph without negative cycles
    cout << "Test Case 1: Basic graph without negative cycles\n";
    vector<BellmanFord::Edge> edges1 = {
        {0, 1, 5}, {0, 2, 8}, {1, 2, 9}, {1, 3, 2}, 
        {2, 3, 6}, {2, 4, 3}, {3, 4, 7}
    };
    int V1 = 5, src1 = 0;
    
    cout << "Graph with " << V1 << " vertices and " << edges1.size() << " edges:\n";
    for (const auto& edge : edges1) {
        cout << edge.src << " -> " << edge.dest << " (weight: " << edge.weight << ")\n";
    }
    cout << "Source vertex: " << src1 << endl;
    
    auto [dist1, hasNegativeCycle1] = BellmanFord::bellmanFord(V1, edges1, src1);
    
    cout << "Shortest distances from source:\n";
    for (int i = 0; i < V1; i++) {
        cout << "Vertex " << i << ": " << (dist1[i] == INT_MAX ? "INFINITY" : to_string(dist1[i])) << endl;
    }
    cout << "Has negative cycle: " << (hasNegativeCycle1 ? "Yes" : "No") << endl;
    
    // Test Case 2: Graph with a negative cycle
    cout << "\nTest Case 2: Graph with a negative cycle\n";
    vector<BellmanFord::Edge> edges2 = {
        {0, 1, 5}, {0, 2, 8}, {1, 2, 9}, {1, 3, 2}, 
        {2, 3, 6}, {3, 2, -4}, {3, 4, 7}, {4, 0, 2}
    };
    int V2 = 5, src2 = 0;
    
    cout << "Graph with " << V2 << " vertices and " << edges2.size() << " edges:\n";
    for (const auto& edge : edges2) {
        cout << edge.src << " -> " << edge.dest << " (weight: " << edge.weight << ")\n";
    }
    cout << "Source vertex: " << src2 << endl;
    
    auto [dist2, hasNegativeCycle2] = BellmanFord::bellmanFord(V2, edges2, src2);
    
    cout << "Shortest distances from source:\n";
    for (int i = 0; i < V2; i++) {
        cout << "Vertex " << i << ": " << (dist2[i] == INT_MAX ? "INFINITY" : to_string(dist2[i])) << endl;
    }
    cout << "Has negative cycle: " << (hasNegativeCycle2 ? "Yes" : "No") << endl;
    
    // Test Case 3: Path reconstruction
    cout << "\nTest Case 3: Path reconstruction\n";
    vector<BellmanFord::Edge> edges3 = {
        {0, 1, 5}, {0, 2, 8}, {1, 2, -4}, {1, 3, 2}, 
        {2, 3, 6}, {2, 4, 3}, {3, 4, 7}
    };
    int V3 = 5, src3 = 0, dest3 = 4;
    
    cout << "Graph with " << V3 << " vertices and " << edges3.size() << " edges:\n";
    for (const auto& edge : edges3) {
        cout << edge.src << " -> " << edge.dest << " (weight: " << edge.weight << ")\n";
    }
    cout << "Source vertex: " << src3 << ", Destination vertex: " << dest3 << endl;
    
    auto [dist3, parent3, hasNegativeCycle3] = BellmanFord::bellmanFordWithPath(V3, edges3, src3);
    
    cout << "Shortest distances from source:\n";
    for (int i = 0; i < V3; i++) {
        cout << "Vertex " << i << ": " << (dist3[i] == INT_MAX ? "INFINITY" : to_string(dist3[i])) << endl;
    }
    cout << "Has negative cycle: " << (hasNegativeCycle3 ? "Yes" : "No") << endl;
    
    vector<int> path3 = BellmanFord::reconstructPath(parent3, dest3);
    cout << "Shortest path from " << src3 << " to " << dest3 << ": ";
    if (path3.empty()) {
        cout << "No path exists" << endl;
    } else {
        for (size_t i = 0; i < path3.size(); i++) {
            cout << path3[i];
            if (i < path3.size() - 1) cout << " -> ";
        }
        cout << endl;
    }
    
    // Test Case 4: Detect nodes affected by negative cycles
    cout << "\nTest Case 4: Detect nodes affected by negative cycles\n";
    vector<BellmanFord::Edge> edges4 = {
        {0, 1, 5}, {1, 2, 2}, {2, 3, 1}, 
        {3, 1, -6}, {3, 4, 3}, {4, 5, 1}
    };
    int V4 = 6, src4 = 0;
    
    cout << "Graph with " << V4 << " vertices and " << edges4.size() << " edges:\n";
    for (const auto& edge : edges4) {
        cout << edge.src << " -> " << edge.dest << " (weight: " << edge.weight << ")\n";
    }
    cout << "Source vertex: " << src4 << endl;
    
    auto [dist4, inNegativeCycle4, hasNegativeCycle4] = BellmanFord::bellmanFordDetectNegativeCycleNodes(V4, edges4, src4);
    
    cout << "Shortest distances from source:\n";
    for (int i = 0; i < V4; i++) {
        cout << "Vertex " << i << ": " << (dist4[i] == INT_MAX ? "INFINITY" : to_string(dist4[i])) 
             << (inNegativeCycle4[i] ? " (affected by negative cycle)" : "") << endl;
    }
    cout << "Has negative cycle: " << (hasNegativeCycle4 ? "Yes" : "No") << endl;
    
    // Test Case 5: Find all negative cycles
    cout << "\nTest Case 5: Find all negative cycles\n";
    vector<BellmanFord::Edge> edges5 = {
        {0, 1, 1}, {1, 2, 2}, {2, 0, -4}, 
        {3, 4, 2}, {4, 5, 3}, {5, 3, -6}
    };
    int V5 = 6;
    
    cout << "Graph with " << V5 << " vertices and " << edges5.size() << " edges:\n";
    for (const auto& edge : edges5) {
        cout << edge.src << " -> " << edge.dest << " (weight: " << edge.weight << ")\n";
    }
    
    vector<vector<int>> negativeCycles5 = BellmanFord::findAllNegativeCycles(V5, edges5);
    
    cout << "All negative cycles (" << negativeCycles5.size() << " cycles):\n";
    for (size_t i = 0; i < negativeCycles5.size(); i++) {
        cout << "Cycle " << i+1 << ": ";
        for (size_t j = 0; j < negativeCycles5[i].size(); j++) {
            cout << negativeCycles5[i][j];
            if (j < negativeCycles5[i].size() - 1) cout << " -> ";
        }
        cout << " -> " << negativeCycles5[i][0] << endl;
    }
    
    // Test Case 6: Shortest path with exactly k edges
    cout << "\nTest Case 6: Shortest path with exactly k edges\n";
    vector<BellmanFord::Edge> edges6 = {
        {0, 1, 5}, {0, 2, 3}, {1, 2, 2}, {1, 3, 6}, 
        {2, 3, 7}, {2, 4, 4}, {3, 4, -1}, {4, 1, -2}
    };
    int V6 = 5, src6 = 0, k6 = 3;
    
    cout << "Graph with " << V6 << " vertices and " << edges6.size() << " edges:\n";
    for (const auto& edge : edges6) {
        cout << edge.src << " -> " << edge.dest << " (weight: " << edge.weight << ")\n";
    }
    cout << "Source vertex: " << src6 << ", Exactly " << k6 << " edges" << endl;
    
    vector<int> dist6 = BellmanFord::shortestPathWithKEdges(V6, edges6, src6, k6);
    
    cout << "Shortest distances from source using exactly " << k6 << " edges:\n";
    for (int i = 0; i < V6; i++) {
        cout << "Vertex " << i << ": " << (dist6[i] == INT_MAX ? "INFINITY" : to_string(dist6[i])) << endl;
    }
    
    // Test Case 7: SPFA (Shortest Path Faster Algorithm)
    cout << "\nTest Case 7: SPFA (Shortest Path Faster Algorithm)\n";
    // Convert edges to adjacency list for SPFA
    vector<vector<pair<int, int>>> adj7(V1);
    for (const auto& edge : edges1) {
        adj7[edge.src].push_back({edge.dest, edge.weight});
    }
    
    cout << "Graph with " << V1 << " vertices and " << edges1.size() << " edges (same as Test Case 1)\n";
    cout << "Source vertex: " << src1 << endl;
    
    auto [distSpfa, hasNegativeCycleSpfa] = BellmanFord::spfa(V1, adj7, src1);
    
    cout << "Shortest distances from source (SPFA):\n";
    for (int i = 0; i < V1; i++) {
        cout << "Vertex " << i << ": " << (distSpfa[i] == INT_MAX ? "INFINITY" : to_string(distSpfa[i])) << endl;
    }
    cout << "Has negative cycle: " << (hasNegativeCycleSpfa ? "Yes" : "No") << endl;
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Algorithm Understanding:
   - The Bellman-Ford algorithm is used to find the shortest paths from a source vertex to all other vertices in a weighted graph.
   - Unlike Dijkstra's algorithm, Bellman-Ford can handle negative weight edges.
   - It can also detect negative weight cycles in the graph.
   - The time complexity is O(V*E), which is less efficient than Dijkstra's O(E*log(V)) for graphs without negative edges.

2. Implementation Details:
   - The core of the algorithm is the relaxation step, which is repeated V-1 times.
   - After V-1 iterations, if we can still relax an edge, then there's a negative cycle.
   - The algorithm can be extended to reconstruct the shortest path using a parent array.
   - SPFA is an optimization of Bellman-Ford that uses a queue to process only vertices whose distances have changed.

3. Edge Cases:
   - Handling unreachable vertices (distance remains INFINITY)
   - Detecting and reporting negative cycles
   - Identifying which vertices are affected by negative cycles
   - Handling graphs with zero-weight edges

4. Applications:
   - Currency exchange (detecting arbitrage opportunities)
   - Network routing protocols
   - Traffic flow analysis
   - Resource allocation with constraints

5. Comparison with Other Algorithms:
   - Dijkstra's: More efficient for non-negative weights, but can't handle negative weights
   - Floyd-Warshall: Finds all-pairs shortest paths, cubic time complexity O(V³)
   - SPFA: Optimized Bellman-Ford, potentially faster but same worst-case complexity

COMMON MISTAKES TO AVOID:
1. Not initializing distances correctly (source vertex should be 0, others INFINITY)
2. Forgetting to check for negative cycles after the main loop
3. Not handling unreachable vertices correctly
4. Confusing the relaxation condition (dist[u] != INT_MAX && dist[u] + weight < dist[v])
5. Inefficient implementation leading to unnecessary iterations

RELATED PROBLEMS:
1. Cheapest Flights Within K Stops (LeetCode 787)
2. Network Delay Time (LeetCode 743)
3. Path With Maximum Minimum Value (LeetCode 1102)
4. Currency Exchange Problem (finding arbitrage opportunities)
5. Path with Maximum Probability (LeetCode 1514)
*/
