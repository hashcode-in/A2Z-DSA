/*
PROBLEM: Shortest Path in DAG (Directed Acyclic Graph)
DIFFICULTY: Hard
COMPANIES: Amazon, Google, Microsoft, Facebook
LEETCODE: Similar to https://leetcode.com/problems/network-delay-time/ with a DAG

PROBLEM STATEMENT:
Given a weighted Directed Acyclic Graph (DAG) and a source vertex 'src',
find the shortest path from 'src' to all other vertices in the graph.
Unlike the unweighted graph case, we need to consider edge weights.

Example:
Input: DAG with 6 vertices (0-5) and edges:
       0 -> 1 (weight 5)
       0 -> 2 (weight 3)
       1 -> 3 (weight 6)
       1 -> 2 (weight 2)
       2 -> 4 (weight 4)
       2 -> 5 (weight 2)
       2 -> 3 (weight 7)
       3 -> 4 (weight -1)
       4 -> 5 (weight -2)
       Source = 0
Output: Shortest distances: [0, 5, 3, 10, 9, 5]

APPROACH & INTUITION:
For a DAG, we can use a more efficient algorithm than Dijkstra's:
1. Perform a topological sort of the DAG
2. Initialize distances to all vertices as infinite except the source
3. Process vertices in topological order:
   a. For each vertex, relax all its outgoing edges
   b. Relaxation: Update the distance to a vertex if a shorter path is found

This approach works because in a DAG, if we process vertices in topological order,
we ensure that by the time we reach a vertex, we have already processed all its predecessors,
so we have the shortest distances to those predecessors.

TIME COMPLEXITY: O(V + E) where V is the number of vertices and E is the number of edges
SPACE COMPLEXITY: O(V) for the distance and topological order arrays

SDE II INTERVIEW FOCUS:
- Understanding why topological sort helps in finding shortest paths in a DAG
- Implementation details of the algorithm
- Handling edge cases (negative weights, disconnected components)
- Time and space complexity analysis compared to Dijkstra's algorithm

VARIATIONS:
1. Find the longest path in a DAG (useful for project scheduling)
2. Count the number of shortest paths from source to all vertices
3. Find the shortest path with constraints (e.g., maximum number of edges)
*/

#include <bits/stdc++.h>
using namespace std;

class ShortestPathDAG {
public:
    // Structure to represent a weighted edge
    struct Edge {
        int to;
        int weight;
        Edge(int t, int w) : to(t), weight(w) {}
    };
    
    // APPROACH 1: Shortest Path in DAG using Topological Sort
    static vector<int> shortestPath(vector<vector<Edge>>& adj, int src, int n) {
        // Step 1: Perform topological sort
        vector<int> topoOrder = topologicalSort(adj, n);
        
        // Step 2: Initialize distances
        vector<int> dist(n, INT_MAX);
        dist[src] = 0;
        
        // Step 3: Process vertices in topological order
        for (int u : topoOrder) {
            // Skip if the current vertex is not reachable
            if (dist[u] != INT_MAX) {
                // Relax all outgoing edges
                for (const Edge& edge : adj[u]) {
                    int v = edge.to;
                    int weight = edge.weight;
                    
                    // Relaxation step
                    if (dist[u] + weight < dist[v]) {
                        dist[v] = dist[u] + weight;
                    }
                }
            }
        }
        
        return dist;
    }
    
private:
    // Helper function to perform topological sort using DFS
    static vector<int> topologicalSort(vector<vector<Edge>>& adj, int n) {
        vector<bool> visited(n, false);
        vector<int> result;
        
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                topologicalSortDFS(adj, i, visited, result);
            }
        }
        
        reverse(result.begin(), result.end());
        return result;
    }
    
    static void topologicalSortDFS(vector<vector<Edge>>& adj, int u, vector<bool>& visited, vector<int>& result) {
        visited[u] = true;
        
        for (const Edge& edge : adj[u]) {
            int v = edge.to;
            if (!visited[v]) {
                topologicalSortDFS(adj, v, visited, result);
            }
        }
        
        result.push_back(u);
    }
    
public:
    // APPROACH 2: Shortest Path in DAG with Path Reconstruction
    static pair<vector<int>, vector<int>> shortestPathWithParent(vector<vector<Edge>>& adj, int src, int n) {
        // Step 1: Perform topological sort
        vector<int> topoOrder = topologicalSort(adj, n);
        
        // Step 2: Initialize distances and parents
        vector<int> dist(n, INT_MAX);
        vector<int> parent(n, -1);
        dist[src] = 0;
        
        // Step 3: Process vertices in topological order
        for (int u : topoOrder) {
            // Skip if the current vertex is not reachable
            if (dist[u] != INT_MAX) {
                // Relax all outgoing edges
                for (const Edge& edge : adj[u]) {
                    int v = edge.to;
                    int weight = edge.weight;
                    
                    // Relaxation step with parent tracking
                    if (dist[u] + weight < dist[v]) {
                        dist[v] = dist[u] + weight;
                        parent[v] = u;
                    }
                }
            }
        }
        
        return {dist, parent};
    }
    
    // Helper function to reconstruct path from source to destination
    static vector<int> reconstructPath(vector<int>& parent, int src, int dest) {
        vector<int> path;
        
        // If destination is unreachable
        if (parent[dest] == -1 && src != dest) {
            return path; // Return empty path
        }
        
        // Start from destination and go back to source using parent array
        for (int at = dest; at != -1; at = parent[at]) {
            path.push_back(at);
        }
        
        // Reverse the path to get it from source to destination
        reverse(path.begin(), path.end());
        
        return path;
    }
    
    // VARIATION 1: Longest Path in DAG
    static vector<int> longestPath(vector<vector<Edge>>& adj, int src, int n) {
        // Create a new graph with negated weights
        vector<vector<Edge>> negatedAdj(n);
        for (int u = 0; u < n; u++) {
            for (const Edge& edge : adj[u]) {
                // Negate the weight to convert shortest path to longest path
                negatedAdj[u].push_back(Edge(edge.to, -edge.weight));
            }
        }
        
        // Find shortest path with negated weights
        vector<int> negatedDist = shortestPath(negatedAdj, src, n);
        
        // Convert back to longest path
        vector<int> longestDist(n, INT_MIN);
        for (int i = 0; i < n; i++) {
            if (negatedDist[i] != INT_MAX) {
                longestDist[i] = -negatedDist[i];
            }
        }
        
        return longestDist;
    }
    
    // VARIATION 2: Count the number of shortest paths
    static vector<int> countShortestPaths(vector<vector<Edge>>& adj, int src, int n) {
        // Step 1: Perform topological sort
        vector<int> topoOrder = topologicalSort(adj, n);
        
        // Step 2: Initialize distances and counts
        vector<int> dist(n, INT_MAX);
        vector<int> count(n, 0);
        dist[src] = 0;
        count[src] = 1; // One way to reach the source from itself
        
        // Step 3: Process vertices in topological order
        for (int u : topoOrder) {
            // Skip if the current vertex is not reachable
            if (dist[u] != INT_MAX) {
                // Relax all outgoing edges
                for (const Edge& edge : adj[u]) {
                    int v = edge.to;
                    int weight = edge.weight;
                    
                    // If a shorter path is found
                    if (dist[u] + weight < dist[v]) {
                        dist[v] = dist[u] + weight;
                        count[v] = count[u]; // Reset count
                    }
                    // If another path with the same distance is found
                    else if (dist[u] + weight == dist[v]) {
                        count[v] += count[u]; // Add to count
                    }
                }
            }
        }
        
        return count;
    }
    
    // VARIATION 3: Shortest path with at most K edges
    static vector<int> shortestPathWithKEdges(vector<vector<Edge>>& adj, int src, int n, int k) {
        // Initialize distances
        vector<vector<int>> dp(k + 1, vector<int>(n, INT_MAX));
        
        // Base case: Distance to source is 0
        for (int i = 0; i <= k; i++) {
            dp[i][src] = 0;
        }
        
        // Fill the dp table
        for (int i = 1; i <= k; i++) {
            for (int u = 0; u < n; u++) {
                // Skip if unreachable with i-1 edges
                if (dp[i-1][u] != INT_MAX) {
                    for (const Edge& edge : adj[u]) {
                        int v = edge.to;
                        int weight = edge.weight;
                        
                        // Update if a shorter path is found using i edges
                        if (dp[i-1][u] + weight < dp[i][v]) {
                            dp[i][v] = dp[i-1][u] + weight;
                        }
                    }
                }
            }
        }
        
        // Return distances with at most k edges
        return dp[k];
    }
};

// Graph utility functions
class GraphUtils {
public:
    // Print a vector
    static void printVector(const vector<int>& vec) {
        for (int i = 0; i < vec.size(); i++) {
            if (vec[i] == INT_MAX) {
                cout << "INF";
            } else if (vec[i] == INT_MIN) {
                cout << "-INF";
            } else {
                cout << vec[i];
            }
            if (i < vec.size() - 1) cout << " ";
        }
        cout << endl;
    }
    
    // Print a path
    static void printPath(const vector<int>& path) {
        if (path.empty()) {
            cout << "No path exists" << endl;
            return;
        }
        
        for (int i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i < path.size() - 1) cout << " -> ";
        }
        cout << endl;
    }
    
    // Create an adjacency list from edge list
    static vector<vector<ShortestPathDAG::Edge>> createAdjList(
        int n, const vector<tuple<int, int, int>>& edges) {
        vector<vector<ShortestPathDAG::Edge>> adj(n);
        for (const auto& [u, v, w] : edges) {
            adj[u].push_back(ShortestPathDAG::Edge(v, w));
        }
        return adj;
    }
};

// Test cases
int main() {
    cout << "=== SHORTEST PATH IN DAG ===\n\n";
    
    // Test Case 1: Basic example
    cout << "Test Case 1: Basic example\n";
    vector<tuple<int, int, int>> edges1 = {
        {0, 1, 5}, {0, 2, 3}, {1, 3, 6}, {1, 2, 2}, 
        {2, 4, 4}, {2, 5, 2}, {2, 3, 7}, {3, 4, -1}, {4, 5, -2}
    };
    int n1 = 6;
    auto adj1 = GraphUtils::createAdjList(n1, edges1);
    
    int src1 = 0;
    cout << "Source: " << src1 << endl;
    
    // Find shortest distances
    vector<int> dist1 = ShortestPathDAG::shortestPath(adj1, src1, n1);
    cout << "Shortest distances: ";
    GraphUtils::printVector(dist1);
    
    // Find shortest paths with parent information
    auto [dist1WithParent, parent1] = ShortestPathDAG::shortestPathWithParent(adj1, src1, n1);
    cout << "Shortest paths:\n";
    for (int i = 0; i < n1; i++) {
        cout << src1 << " to " << i << ": ";
        vector<int> path = ShortestPathDAG::reconstructPath(parent1, src1, i);
        GraphUtils::printPath(path);
    }
    
    // Test Case 2: DAG with negative weights
    cout << "\nTest Case 2: DAG with negative weights\n";
    vector<tuple<int, int, int>> edges2 = {
        {0, 1, 2}, {0, 2, 1}, {1, 2, -2}, {1, 3, -1},
        {2, 3, 3}, {2, 4, 7}, {3, 4, -2}
    };
    int n2 = 5;
    auto adj2 = GraphUtils::createAdjList(n2, edges2);
    
    int src2 = 0;
    cout << "Source: " << src2 << endl;
    
    // Find shortest distances
    vector<int> dist2 = ShortestPathDAG::shortestPath(adj2, src2, n2);
    cout << "Shortest distances: ";
    GraphUtils::printVector(dist2);
    
    // Test Case 3: Longest path in DAG
    cout << "\nTest Case 3: Longest path in DAG\n";
    vector<tuple<int, int, int>> edges3 = {
        {0, 1, 3}, {0, 2, 2}, {1, 3, 4}, {2, 3, 1}, {2, 4, 3}, {3, 4, 5}
    };
    int n3 = 5;
    auto adj3 = GraphUtils::createAdjList(n3, edges3);
    
    int src3 = 0;
    cout << "Source: " << src3 << endl;
    
    // Find longest distances
    vector<int> longestDist3 = ShortestPathDAG::longestPath(adj3, src3, n3);
    cout << "Longest distances: ";
    GraphUtils::printVector(longestDist3);
    
    // Test Case 4: Count shortest paths
    cout << "\nTest Case 4: Count shortest paths\n";
    vector<tuple<int, int, int>> edges4 = {
        {0, 1, 1}, {0, 2, 4}, {1, 2, 2}, {1, 3, 6},
        {2, 3, 3}, {2, 4, 1}, {3, 4, 2}
    };
    int n4 = 5;
    auto adj4 = GraphUtils::createAdjList(n4, edges4);
    
    int src4 = 0;
    cout << "Source: " << src4 << endl;
    
    // Count shortest paths
    vector<int> count4 = ShortestPathDAG::countShortestPaths(adj4, src4, n4);
    cout << "Number of shortest paths: ";
    GraphUtils::printVector(count4);
    
    // Test Case 5: Shortest path with at most K edges
    cout << "\nTest Case 5: Shortest path with at most K edges\n";
    int k5 = 2;
    cout << "Maximum edges allowed: " << k5 << endl;
    
    // Find shortest distances with at most k edges
    vector<int> distK5 = ShortestPathDAG::shortestPathWithKEdges(adj4, src4, n4, k5);
    cout << "Shortest distances with at most " << k5 << " edges: ";
    GraphUtils::printVector(distK5);
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. DAG Shortest Path vs. Dijkstra's Algorithm:
   - DAG shortest path algorithm has O(V + E) time complexity, better than Dijkstra's O(V log V + E)
   - DAG shortest path algorithm works with negative weight edges, Dijkstra's doesn't
   - Both algorithms guarantee shortest paths, but DAG algorithm uses the specific property of topological ordering

2. Applications:
   - Project scheduling (Critical Path Method)
   - Pipeline processing systems
   - Dependency resolution in build systems
   - Sequence alignment in bioinformatics

3. Edge Cases:
   - Negative weight edges: DAG algorithm handles them correctly
   - Unreachable vertices: Will have distance as INT_MAX
   - Multiple shortest paths: Can be counted or enumerated
   - Source vertex: Distance to itself is always 0

4. Optimizations:
   - Early termination: If only interested in the shortest path to a specific destination
   - Memoization: Store topological order if needed for multiple source queries
   - Path compression: For efficient path reconstruction

5. Extensions:
   - Longest path in a DAG (by negating weights)
   - Count the number of shortest paths
   - Constrained shortest paths (e.g., with at most K edges)

COMMON MISTAKES TO AVOID:
1. Not checking if the graph is actually a DAG (has no cycles)
2. Incorrectly performing topological sort
3. Not handling unreachable vertices correctly
4. Confusion between relaxation in Dijkstra's and DAG shortest path algorithms
5. Not considering negative weight edges (which are valid in DAGs)

RELATED PROBLEMS:
1. Critical Path Method (longest path in a DAG)
2. Task Scheduling with Constraints
3. Sequence Alignment in Computational Biology
4. Bellman-Ford Algorithm (for graphs with negative edges but possibly cycles)
5. Johnson's Algorithm (for all-pairs shortest paths with negative edges)

REAL-WORLD APPLICATIONS:
1. Project Management: Finding critical paths in project networks
2. Build Systems: Resolving dependencies efficiently
3. Data Processing Pipelines: Optimizing flow of operations
4. Compiler Optimization: Instruction scheduling
5. Network Routing: Finding optimal paths in layered networks
*/
