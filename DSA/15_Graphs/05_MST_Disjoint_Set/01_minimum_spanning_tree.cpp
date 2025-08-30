/*
PROBLEM: Minimum Spanning Tree
DIFFICULTY: Medium
COMPANIES: Amazon, Microsoft, Google, Facebook
LEETCODE: No direct problem, but used in many applications

PROBLEM STATEMENT:
A Minimum Spanning Tree (MST) is a subset of edges in an undirected weighted graph that connects all the vertices together with the minimum possible total edge weight. In other words, an MST is a spanning tree whose sum of edge weights is as small as possible.

Given an undirected weighted graph, find the minimum spanning tree and return the sum of its edge weights.

Example:
Input: Edges = [(0,1,10), (0,2,6), (0,3,5), (1,3,15), (2,3,4)]
Output: 19
Explanation: The MST includes edges (0,3,5), (2,3,4), and (0,1,10), with a total weight of 5 + 4 + 10 = 19.

APPROACH & INTUITION:
There are two classic algorithms for finding the MST:

1. Kruskal's Algorithm:
   - Sort all edges in non-decreasing order of their weight
   - Keep a set of edges in the MST, initially empty
   - Iterate through each edge in sorted order:
     - If including the edge doesn't create a cycle, add it to the MST
     - Otherwise, discard it
   - Continue until we have (V-1) edges in the MST

2. Prim's Algorithm:
   - Start with any vertex (typically vertex 0)
   - Keep a set of vertices in the MST, initially containing just the start vertex
   - Keep a priority queue of edges, initially containing all edges connected to the start vertex
   - While the MST doesn't include all vertices:
     - Select the edge with minimum weight that connects a vertex in the MST to a vertex outside the MST
     - Add the outside vertex to the MST
     - Add all edges connected to the newly added vertex to the priority queue

Both algorithms guarantee the correct MST, but:
- Kruskal's is more efficient for sparse graphs (fewer edges): O(E log E)
- Prim's is more efficient for dense graphs (many edges): O(E log V)

In this implementation, we'll focus on understanding the MST concept and then implement both algorithms.

TIME COMPLEXITY: 
- Kruskal's: O(E log E) due to sorting edges
- Prim's: O(E log V) due to priority queue operations

SPACE COMPLEXITY: 
- Kruskal's: O(V) for the disjoint-set data structure
- Prim's: O(V + E) for the priority queue and visited array

SDE II INTERVIEW FOCUS:
- Understanding the difference between Kruskal's and Prim's algorithms
- Implementing efficient disjoint-set data structure for Kruskal's
- Handling disconnected components correctly
- Optimizations for both algorithms
*/

#include <bits/stdc++.h>
using namespace std;

class MinimumSpanningTree {
public:
    // Edge structure to represent graph edges
    struct Edge {
        int src, dest, weight;
        
        Edge(int s, int d, int w) : src(s), dest(d), weight(w) {}
        
        // For sorting edges by weight
        bool operator<(const Edge& other) const {
            return weight < other.weight;
        }
    };
    
    // Disjoint-Set (Union-Find) data structure for Kruskal's algorithm
    class DisjointSet {
    private:
        vector<int> parent, rank;
        
    public:
        DisjointSet(int n) {
            parent.resize(n);
            rank.resize(n, 0);
            
            // Each vertex is initially in its own set
            for (int i = 0; i < n; i++) {
                parent[i] = i;
            }
        }
        
        // Find the representative (or parent) of the set that includes x
        int find(int x) {
            // Path compression: Make every examined node point directly to the root
            if (parent[x] != x) {
                parent[x] = find(parent[x]);
            }
            return parent[x];
        }
        
        // Union by rank: Attach smaller rank tree under root of higher rank tree
        void unionSets(int x, int y) {
            int rootX = find(x);
            int rootY = find(y);
            
            if (rootX == rootY) return;
            
            if (rank[rootX] < rank[rootY]) {
                parent[rootX] = rootY;
            } else if (rank[rootX] > rank[rootY]) {
                parent[rootY] = rootX;
            } else {
                parent[rootY] = rootX;
                rank[rootX]++;
            }
        }
    };
    
public:
    // APPROACH 1: Kruskal's Algorithm for MST
    static pair<int, vector<Edge>> kruskalMST(int V, vector<Edge>& edges) {
        // Sort edges in non-decreasing order by weight
        sort(edges.begin(), edges.end());
        
        // Create disjoint sets for detecting cycles
        DisjointSet ds(V);
        
        // Result: sum of weights and edges in the MST
        int mstWeight = 0;
        vector<Edge> mstEdges;
        
        // Process edges in order of increasing weight
        for (const Edge& edge : edges) {
            int u = edge.src;
            int v = edge.dest;
            int w = edge.weight;
            
            // Check if including this edge creates a cycle
            if (ds.find(u) != ds.find(v)) {
                // Include this edge in MST
                mstWeight += w;
                mstEdges.push_back(edge);
                
                // Union the sets
                ds.unionSets(u, v);
            }
        }
        
        // Check if we have a valid MST (should have V-1 edges)
        if (mstEdges.size() != V - 1) {
            // Graph is not connected, no valid MST
            return {-1, {}};
        }
        
        return {mstWeight, mstEdges};
    }
    
    // APPROACH 2: Prim's Algorithm for MST
    static pair<int, vector<Edge>> primMST(int V, vector<vector<pair<int, int>>>& adj) {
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
            
            // If adding this edge doesn't create a cycle
            if (!inMST[v]) {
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
        }
        
        // Check if we have a valid MST (should have V-1 edges)
        if (mstEdges.size() != V - 1) {
            // Graph is not connected, no valid MST
            return {-1, {}};
        }
        
        return {mstWeight, mstEdges};
    }
    
    // Convert edge list to adjacency list representation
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
    
    // VARIATION 1: Check if a given graph is a Minimum Spanning Tree
    static bool isMinimumSpanningTree(int V, vector<Edge>& allEdges, vector<Edge>& treeEdges) {
        // A tree should have exactly V-1 edges
        if (treeEdges.size() != V - 1) {
            return false;
        }
        
        // Check if the tree is connected
        DisjointSet ds(V);
        for (const Edge& edge : treeEdges) {
            ds.unionSets(edge.src, edge.dest);
        }
        
        int representative = ds.find(0);
        for (int i = 1; i < V; i++) {
            if (ds.find(i) != representative) {
                return false; // Not connected
            }
        }
        
        // Check if the total weight is minimum
        int treeWeight = 0;
        for (const Edge& edge : treeEdges) {
            treeWeight += edge.weight;
        }
        
        // Find the MST weight using Kruskal's algorithm
        auto [mstWeight, _] = kruskalMST(V, allEdges);
        
        return treeWeight == mstWeight;
    }
    
    // VARIATION 2: Find the Second Best Minimum Spanning Tree
    static pair<int, vector<Edge>> secondBestMST(int V, vector<Edge>& edges) {
        // Find the Minimum Spanning Tree first
        auto [mstWeight, mstEdges] = kruskalMST(V, edges);
        
        if (mstWeight == -1) {
            return {-1, {}}; // No MST exists
        }
        
        int secondBestWeight = INT_MAX;
        vector<Edge> secondBestEdges;
        
        // For each edge in the MST, find a replacement that gives the second best MST
        for (int i = 0; i < mstEdges.size(); i++) {
            // Remove one edge from the MST
            Edge removedEdge = mstEdges[i];
            
            // Create a new set of edges excluding the removed edge
            vector<Edge> remainingEdges;
            for (const Edge& edge : edges) {
                // Skip the edge if it's the removed edge
                if (edge.src == removedEdge.src && edge.dest == removedEdge.dest && 
                    edge.weight == removedEdge.weight) {
                    continue;
                }
                // Skip the edge if it's the same edge in the opposite direction
                if (edge.src == removedEdge.dest && edge.dest == removedEdge.src && 
                    edge.weight == removedEdge.weight) {
                    continue;
                }
                remainingEdges.push_back(edge);
            }
            
            // Find the MST with the remaining edges
            auto [newWeight, newEdges] = kruskalMST(V, remainingEdges);
            
            // If a valid MST exists and it's better than the current second best
            if (newWeight != -1 && newWeight > mstWeight && newWeight < secondBestWeight) {
                secondBestWeight = newWeight;
                secondBestEdges = newEdges;
            }
        }
        
        if (secondBestWeight == INT_MAX) {
            return {-1, {}}; // No second best MST
        }
        
        return {secondBestWeight, secondBestEdges};
    }
    
    // VARIATION 3: Maximum Spanning Tree (find a spanning tree with maximum total weight)
    static pair<int, vector<Edge>> maximumSpanningTree(int V, vector<Edge>& edges) {
        // Negate all edge weights
        vector<Edge> negatedEdges;
        for (const Edge& edge : edges) {
            negatedEdges.push_back({edge.src, edge.dest, -edge.weight});
        }
        
        // Apply Kruskal's algorithm with negated weights
        auto [negatedWeight, mstEdges] = kruskalMST(V, negatedEdges);
        
        if (negatedWeight == -1) {
            return {-1, {}}; // No spanning tree
        }
        
        // Calculate the actual weight and restore original weights
        int maxWeight = 0;
        vector<Edge> maxEdges;
        for (const Edge& edge : mstEdges) {
            maxWeight += -edge.weight; // Negate back
            maxEdges.push_back({edge.src, edge.dest, -edge.weight}); // Restore original weight
        }
        
        return {maxWeight, maxEdges};
    }
};

// Test cases
int main() {
    cout << "=== MINIMUM SPANNING TREE ===\n\n";
    
    // Test Case 1: Basic example
    cout << "Test Case 1: Basic example\n";
    vector<MinimumSpanningTree::Edge> edges1 = {
        {0, 1, 10}, {0, 2, 6}, {0, 3, 5}, {1, 3, 15}, {2, 3, 4}
    };
    int V1 = 4;
    
    cout << "Graph with " << V1 << " vertices and the following edges:\n";
    for (const auto& edge : edges1) {
        cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
    }
    
    // Find MST using Kruskal's algorithm
    auto [weight1_kruskal, mstEdges1_kruskal] = MinimumSpanningTree::kruskalMST(V1, edges1);
    
    cout << "MST using Kruskal's algorithm:\n";
    if (weight1_kruskal == -1) {
        cout << "No MST exists (graph is not connected)\n";
    } else {
        cout << "Total weight: " << weight1_kruskal << endl;
        cout << "Edges in MST:\n";
        for (const auto& edge : mstEdges1_kruskal) {
            cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
        }
    }
    
    // Find MST using Prim's algorithm
    auto adj1 = MinimumSpanningTree::edgesToAdjList(V1, edges1);
    auto [weight1_prim, mstEdges1_prim] = MinimumSpanningTree::primMST(V1, adj1);
    
    cout << "\nMST using Prim's algorithm:\n";
    if (weight1_prim == -1) {
        cout << "No MST exists (graph is not connected)\n";
    } else {
        cout << "Total weight: " << weight1_prim << endl;
        cout << "Edges in MST:\n";
        for (const auto& edge : mstEdges1_prim) {
            cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
        }
    }
    
    // Test Case 2: Disconnected graph
    cout << "\nTest Case 2: Disconnected graph\n";
    vector<MinimumSpanningTree::Edge> edges2 = {
        {0, 1, 10}, {0, 2, 6}, {3, 4, 5}
    };
    int V2 = 5;
    
    cout << "Graph with " << V2 << " vertices and the following edges:\n";
    for (const auto& edge : edges2) {
        cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
    }
    
    auto [weight2, mstEdges2] = MinimumSpanningTree::kruskalMST(V2, edges2);
    
    cout << "MST using Kruskal's algorithm:\n";
    if (weight2 == -1) {
        cout << "No MST exists (graph is not connected)\n";
    } else {
        cout << "Total weight: " << weight2 << endl;
    }
    
    // Test Case 3: Check if a given tree is an MST
    cout << "\nTest Case 3: Check if a given tree is an MST\n";
    vector<MinimumSpanningTree::Edge> edges3 = {
        {0, 1, 10}, {0, 2, 6}, {0, 3, 5}, {1, 3, 15}, {2, 3, 4}
    };
    vector<MinimumSpanningTree::Edge> tree3 = {
        {0, 1, 10}, {0, 3, 5}, {2, 3, 4}
    };
    int V3 = 4;
    
    cout << "Graph with " << V3 << " vertices and the following edges:\n";
    for (const auto& edge : edges3) {
        cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
    }
    
    cout << "Tree to check:\n";
    for (const auto& edge : tree3) {
        cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
    }
    
    bool isMST3 = MinimumSpanningTree::isMinimumSpanningTree(V3, edges3, tree3);
    cout << "Is this tree an MST? " << (isMST3 ? "Yes" : "No") << endl;
    
    // Test Case 4: Second Best MST
    cout << "\nTest Case 4: Second Best MST\n";
    vector<MinimumSpanningTree::Edge> edges4 = {
        {0, 1, 1}, {0, 2, 2}, {1, 2, 3}, {1, 3, 4}, {2, 3, 5}
    };
    int V4 = 4;
    
    cout << "Graph with " << V4 << " vertices and the following edges:\n";
    for (const auto& edge : edges4) {
        cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
    }
    
    auto [weight4_best, mstEdges4_best] = MinimumSpanningTree::kruskalMST(V4, edges4);
    cout << "Best MST weight: " << weight4_best << endl;
    
    auto [weight4_second, mstEdges4_second] = MinimumSpanningTree::secondBestMST(V4, edges4);
    
    cout << "Second Best MST:\n";
    if (weight4_second == -1) {
        cout << "No second best MST exists\n";
    } else {
        cout << "Total weight: " << weight4_second << endl;
        cout << "Edges in Second Best MST:\n";
        for (const auto& edge : mstEdges4_second) {
            cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
        }
    }
    
    // Test Case 5: Maximum Spanning Tree
    cout << "\nTest Case 5: Maximum Spanning Tree\n";
    vector<MinimumSpanningTree::Edge> edges5 = {
        {0, 1, 10}, {0, 2, 6}, {0, 3, 5}, {1, 3, 15}, {2, 3, 4}
    };
    int V5 = 4;
    
    cout << "Graph with " << V5 << " vertices and the following edges:\n";
    for (const auto& edge : edges5) {
        cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
    }
    
    auto [maxWeight5, maxEdges5] = MinimumSpanningTree::maximumSpanningTree(V5, edges5);
    
    cout << "Maximum Spanning Tree:\n";
    if (maxWeight5 == -1) {
        cout << "No spanning tree exists\n";
    } else {
        cout << "Total weight: " << maxWeight5 << endl;
        cout << "Edges in Maximum Spanning Tree:\n";
        for (const auto& edge : maxEdges5) {
            cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
        }
    }
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Algorithm Selection:
   - Kruskal's vs Prim's algorithm: When to use each
   - Time complexity analysis: Kruskal's O(E log E), Prim's O(E log V)
   - Space complexity considerations

2. Implementation Details:
   - Efficient disjoint-set implementation with path compression and union by rank
   - Priority queue usage in Prim's algorithm
   - Edge sorting in Kruskal's algorithm

3. Edge Cases:
   - Disconnected graphs (no spanning tree exists)
   - Multiple edges with the same weight (how algorithms handle ties)
   - Negative weight edges (both algorithms work fine with negative weights)

4. Applications:
   - Network design (minimum cost to connect all nodes)
   - Circuit design
   - Cluster analysis
   - Approximation algorithms for NP-hard problems (e.g., Traveling Salesman)

5. Variations:
   - Maximum Spanning Tree (negate all weights and run MST algorithm)
   - Second Best Spanning Tree
   - Constrained Minimum Spanning Tree (e.g., with degree constraints)

COMMON MISTAKES TO AVOID:
1. Not checking if the graph is connected
2. Inefficient disjoint-set implementation
3. Not handling undirected edges correctly
4. Incorrect cycle detection
5. Not sorting edges for Kruskal's algorithm

RELATED PROBLEMS:
1. Minimum Spanning Tree Verification
2. Second Best Minimum Spanning Tree
3. Maximum Spanning Tree
4. Bottleneck Spanning Tree
5. Minimum Spanning Tree with Additional Constraints
*/
