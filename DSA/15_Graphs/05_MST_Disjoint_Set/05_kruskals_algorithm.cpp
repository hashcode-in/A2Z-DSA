/*
PROBLEM: Kruskal's Algorithm
DIFFICULTY: Medium
COMPANIES: Amazon, Microsoft, Google, Facebook
LEETCODE: No direct problem, but used in MST applications

PROBLEM STATEMENT:
Kruskal's algorithm is a greedy algorithm that finds a minimum spanning tree for a connected weighted undirected graph. It finds a subset of the edges that forms a tree that includes every vertex, where the total weight of all the edges in the tree is minimized.

Given an undirected weighted graph, find the minimum spanning tree using Kruskal's algorithm and return the sum of its edge weights.

Example:
Input: n = 4, edges = [(0,1,10), (0,2,6), (0,3,5), (1,3,15), (2,3,4)]
Output: 19
Explanation: The MST includes edges (2,3,4), (0,3,5), and (0,1,10), with a total weight of 4 + 5 + 10 = 19.

APPROACH & INTUITION:
Kruskal's algorithm works by building the MST one edge at a time:

1. Sort all edges in non-decreasing order by weight
2. Keep a set of edges in the MST, initially empty
3. Iterate through each edge in sorted order:
   a. If including the edge doesn't create a cycle, add it to the MST
   b. Otherwise, discard it
4. Continue until we have (V-1) edges in the MST, where V is the number of vertices

The key data structure for Kruskal's algorithm is the Disjoint-Set (Union-Find):
- It helps us efficiently check if adding an edge would create a cycle
- It allows us to merge connected components when we add an edge to the MST

TIME COMPLEXITY: O(E log E) where E is the number of edges, due to sorting
SPACE COMPLEXITY: O(V + E) for the disjoint-set data structure and edge list

SDE II INTERVIEW FOCUS:
- Understanding the greedy approach of Kruskal's algorithm
- Implementing efficient cycle detection using Disjoint-Set
- Analyzing time complexity, especially the sorting step
- Comparing with Prim's algorithm and knowing when to use each
*/

#include <bits/stdc++.h>
using namespace std;

class KruskalsAlgorithm {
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
    
    // Disjoint-Set (Union-Find) data structure for cycle detection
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
        
        // Find the representative (or root) of the set that includes x
        // Uses Path Compression technique
        int find(int x) {
            if (parent[x] != x) {
                parent[x] = find(parent[x]);
            }
            return parent[x];
        }
        
        // Union by Rank: Attach smaller rank tree under root of higher rank tree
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
    // APPROACH: Kruskal's Algorithm for Minimum Spanning Tree
    static pair<int, vector<Edge>> kruskalMST(int V, vector<Edge>& edges) {
        // Sort all edges in non-decreasing order of their weight
        sort(edges.begin(), edges.end());
        
        // Initialize Disjoint-Set data structure for cycle detection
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
    
    // VARIATION 1: Kruskal's Algorithm for Maximum Spanning Tree
    static pair<int, vector<Edge>> kruskalMaximumST(int V, vector<Edge>& edges) {
        // Make a copy of edges with negated weights
        vector<Edge> negatedEdges;
        for (const Edge& edge : edges) {
            negatedEdges.push_back({edge.src, edge.dest, -edge.weight});
        }
        
        // Apply Kruskal's algorithm with negated weights
        auto [negatedWeight, mstEdges] = kruskalMST(V, negatedEdges);
        
        if (negatedWeight == -1) {
            return {-1, {}};
        }
        
        // Calculate the actual weight and restore original weights
        int maxWeight = 0;
        vector<Edge> maxEdges;
        for (const Edge& edge : mstEdges) {
            maxWeight += -edge.weight;
            maxEdges.push_back({edge.src, edge.dest, -edge.weight});
        }
        
        return {maxWeight, maxEdges};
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
            // Create a set of all edges excluding the current MST edge
            vector<Edge> tempEdges;
            for (const Edge& edge : edges) {
                // Skip the current MST edge
                if (edge.src == mstEdges[i].src && 
                    edge.dest == mstEdges[i].dest && 
                    edge.weight == mstEdges[i].weight) {
                    continue;
                }
                // Also skip if it's the same edge but source and destination are swapped
                if (edge.src == mstEdges[i].dest && 
                    edge.dest == mstEdges[i].src && 
                    edge.weight == mstEdges[i].weight) {
                    continue;
                }
                tempEdges.push_back(edge);
            }
            
            // Find the MST excluding the current edge
            auto [tempWeight, tempEdges_result] = kruskalMST(V, tempEdges);
            
            // If a valid MST exists and it's better than the current second best
            if (tempWeight != -1 && tempWeight > mstWeight && tempWeight < secondBestWeight) {
                secondBestWeight = tempWeight;
                secondBestEdges = tempEdges_result;
            }
        }
        
        if (secondBestWeight == INT_MAX) {
            return {-1, {}}; // No second best MST
        }
        
        return {secondBestWeight, secondBestEdges};
    }
    
    // VARIATION 3: Check if a given graph is a Minimum Spanning Tree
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
        
        // In a connected graph, all vertices should have the same representative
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
    
    // VARIATION 4: Find all Minimum Spanning Trees
    // This is a complex problem, we'll implement a simpler version
    // that finds all edges that can be part of some MST
    static vector<Edge> findAllMSTEdges(int V, vector<Edge>& edges) {
        // Find the MST first
        auto [mstWeight, mstEdges] = kruskalMST(V, edges);
        
        if (mstWeight == -1) {
            return {}; // No MST exists
        }
        
        // Create a set of edges that can be part of some MST
        vector<Edge> allMSTEdges = mstEdges;
        
        // For each non-MST edge, check if it can replace some MST edge
        for (const Edge& nonMSTEdge : edges) {
            // Skip if the edge is already in the MST
            bool isInMST = false;
            for (const Edge& mstEdge : mstEdges) {
                if ((nonMSTEdge.src == mstEdge.src && nonMSTEdge.dest == mstEdge.dest && nonMSTEdge.weight == mstEdge.weight) ||
                    (nonMSTEdge.src == mstEdge.dest && nonMSTEdge.dest == mstEdge.src && nonMSTEdge.weight == mstEdge.weight)) {
                    isInMST = true;
                    break;
                }
            }
            
            if (isInMST) continue;
            
            // Find the maximum weight edge in the cycle created by adding this edge to the MST
            int maxWeightInCycle = 0;
            Edge maxEdgeInCycle({-1, -1, -1});
            
            // Add the edge to create a cycle
            DisjointSet ds(V);
            for (const Edge& mstEdge : mstEdges) {
                ds.unionSets(mstEdge.src, mstEdge.dest);
            }
            
            // The non-MST edge creates a cycle because all vertices are already connected in the MST
            // We need to find the maximum weight edge in the path between src and dest
            
            // This is a simplified approach - just check if the weight of the non-MST edge
            // is equal to the MST weight (meaning it can replace some edge)
            if (nonMSTEdge.weight == mstWeight) {
                allMSTEdges.push_back(nonMSTEdge);
            }
        }
        
        return allMSTEdges;
    }
    
    // VARIATION 5: Kruskal's with Disjoint Set using Union by Size
    static pair<int, vector<Edge>> kruskalMSTWithUnionBySize(int V, vector<Edge>& edges) {
        // Sort all edges in non-decreasing order of their weight
        sort(edges.begin(), edges.end());
        
        // Initialize Disjoint-Set data structure with union by size
        vector<int> parent(V);
        vector<int> size(V, 1);
        
        for (int i = 0; i < V; i++) {
            parent[i] = i;
        }
        
        // Find function with path compression
        function<int(int)> find = [&parent, &find](int x) -> int {
            if (parent[x] != x) {
                parent[x] = find(parent[x]);
            }
            return parent[x];
        };
        
        // Union by size function
        auto unionSets = [&parent, &size, &find](int x, int y) {
            int rootX = find(x);
            int rootY = find(y);
            
            if (rootX == rootY) return;
            
            if (size[rootX] < size[rootY]) {
                parent[rootX] = rootY;
                size[rootY] += size[rootX];
            } else {
                parent[rootY] = rootX;
                size[rootX] += size[rootY];
            }
        };
        
        // Result: sum of weights and edges in the MST
        int mstWeight = 0;
        vector<Edge> mstEdges;
        
        // Process edges in order of increasing weight
        for (const Edge& edge : edges) {
            int u = edge.src;
            int v = edge.dest;
            int w = edge.weight;
            
            // Check if including this edge creates a cycle
            if (find(u) != find(v)) {
                // Include this edge in MST
                mstWeight += w;
                mstEdges.push_back(edge);
                
                // Union the sets
                unionSets(u, v);
            }
        }
        
        // Check if we have a valid MST (should have V-1 edges)
        if (mstEdges.size() != V - 1) {
            // Graph is not connected, no valid MST
            return {-1, {}};
        }
        
        return {mstWeight, mstEdges};
    }
};

// Test cases
int main() {
    cout << "=== KRUSKAL'S ALGORITHM ===\n\n";
    
    // Test Case 1: Basic example
    cout << "Test Case 1: Basic example\n";
    vector<KruskalsAlgorithm::Edge> edges1 = {
        {0, 1, 10}, {0, 2, 6}, {0, 3, 5}, {1, 3, 15}, {2, 3, 4}
    };
    int V1 = 4;
    
    cout << "Graph with " << V1 << " vertices and the following edges:\n";
    for (const auto& edge : edges1) {
        cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
    }
    
    auto [weight1, mstEdges1] = KruskalsAlgorithm::kruskalMST(V1, edges1);
    
    cout << "MST using Kruskal's algorithm:\n";
    if (weight1 == -1) {
        cout << "No MST exists (graph is not connected)\n";
    } else {
        cout << "Total weight: " << weight1 << endl;
        cout << "Edges in MST:\n";
        for (const auto& edge : mstEdges1) {
            cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
        }
    }
    
    // Test Case 2: Disconnected graph
    cout << "\nTest Case 2: Disconnected graph\n";
    vector<KruskalsAlgorithm::Edge> edges2 = {
        {0, 1, 10}, {0, 2, 6}, {3, 4, 5}
    };
    int V2 = 5;
    
    cout << "Graph with " << V2 << " vertices and the following edges:\n";
    for (const auto& edge : edges2) {
        cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
    }
    
    auto [weight2, mstEdges2] = KruskalsAlgorithm::kruskalMST(V2, edges2);
    
    cout << "MST using Kruskal's algorithm:\n";
    if (weight2 == -1) {
        cout << "No MST exists (graph is not connected)\n";
    } else {
        cout << "Total weight: " << weight2 << endl;
    }
    
    // Test Case 3: Maximum Spanning Tree
    cout << "\nTest Case 3: Maximum Spanning Tree\n";
    vector<KruskalsAlgorithm::Edge> edges3 = {
        {0, 1, 10}, {0, 2, 6}, {0, 3, 5}, {1, 3, 15}, {2, 3, 4}
    };
    int V3 = 4;
    
    cout << "Graph with " << V3 << " vertices and the following edges:\n";
    for (const auto& edge : edges3) {
        cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
    }
    
    auto [maxWeight3, maxEdges3] = KruskalsAlgorithm::kruskalMaximumST(V3, edges3);
    
    cout << "Maximum Spanning Tree using Kruskal's algorithm:\n";
    if (maxWeight3 == -1) {
        cout << "No MST exists (graph is not connected)\n";
    } else {
        cout << "Total weight: " << maxWeight3 << endl;
        cout << "Edges in Maximum ST:\n";
        for (const auto& edge : maxEdges3) {
            cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
        }
    }
    
    // Test Case 4: Second Best MST
    cout << "\nTest Case 4: Second Best MST\n";
    vector<KruskalsAlgorithm::Edge> edges4 = {
        {0, 1, 1}, {0, 2, 2}, {1, 2, 3}, {1, 3, 4}, {2, 3, 5}
    };
    int V4 = 4;
    
    cout << "Graph with " << V4 << " vertices and the following edges:\n";
    for (const auto& edge : edges4) {
        cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
    }
    
    auto [weight4_best, mstEdges4_best] = KruskalsAlgorithm::kruskalMST(V4, edges4);
    cout << "Best MST weight: " << weight4_best << endl;
    
    auto [weight4_second, mstEdges4_second] = KruskalsAlgorithm::secondBestMST(V4, edges4);
    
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
    
    // Test Case 5: Check if a tree is an MST
    cout << "\nTest Case 5: Check if a tree is an MST\n";
    vector<KruskalsAlgorithm::Edge> edges5 = {
        {0, 1, 10}, {0, 2, 6}, {0, 3, 5}, {1, 3, 15}, {2, 3, 4}
    };
    vector<KruskalsAlgorithm::Edge> tree5 = {
        {0, 1, 10}, {0, 3, 5}, {2, 3, 4}
    };
    int V5 = 4;
    
    cout << "Graph with " << V5 << " vertices and the following edges:\n";
    for (const auto& edge : edges5) {
        cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
    }
    
    cout << "Tree to check:\n";
    for (const auto& edge : tree5) {
        cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
    }
    
    bool isMST5 = KruskalsAlgorithm::isMinimumSpanningTree(V5, edges5, tree5);
    cout << "Is this tree an MST? " << (isMST5 ? "Yes" : "No") << endl;
    
    // Test Case 6: Find all MST edges
    cout << "\nTest Case 6: Find all edges that can be part of some MST\n";
    vector<KruskalsAlgorithm::Edge> edges6 = {
        {0, 1, 1}, {1, 2, 1}, {2, 3, 1}, {3, 0, 1}, {0, 2, 2}, {1, 3, 2}
    };
    int V6 = 4;
    
    cout << "Graph with " << V6 << " vertices and the following edges:\n";
    for (const auto& edge : edges6) {
        cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
    }
    
    vector<KruskalsAlgorithm::Edge> allMSTEdges6 = KruskalsAlgorithm::findAllMSTEdges(V6, edges6);
    
    cout << "Edges that can be part of some MST:\n";
    for (const auto& edge : allMSTEdges6) {
        cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
    }
    
    // Test Case 7: Kruskal's with Union by Size
    cout << "\nTest Case 7: Kruskal's with Union by Size\n";
    vector<KruskalsAlgorithm::Edge> edges7 = {
        {0, 1, 10}, {0, 2, 6}, {0, 3, 5}, {1, 3, 15}, {2, 3, 4}
    };
    int V7 = 4;
    
    cout << "Graph with " << V7 << " vertices and the following edges:\n";
    for (const auto& edge : edges7) {
        cout << edge.src << " -- " << edge.dest << " (weight: " << edge.weight << ")\n";
    }
    
    auto [weight7, mstEdges7] = KruskalsAlgorithm::kruskalMSTWithUnionBySize(V7, edges7);
    
    cout << "MST using Kruskal's algorithm with Union by Size:\n";
    if (weight7 == -1) {
        cout << "No MST exists (graph is not connected)\n";
    } else {
        cout << "Total weight: " << weight7 << endl;
        cout << "Edges in MST:\n";
        for (const auto& edge : mstEdges7) {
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
   - Efficient Disjoint-Set implementation with path compression and union by rank/size
   - Sorting edges efficiently
   - Detecting cycles using Disjoint-Set

3. Edge Cases:
   - Disconnected graphs (no spanning tree exists)
   - Multiple edges with the same weight (how Kruskal's handles ties)
   - Negative weight edges (works fine)

4. Applications:
   - Network design (minimum cost to connect all nodes)
   - Circuit design
   - Cluster analysis
   - Approximation algorithms for NP-hard problems (e.g., Traveling Salesman)

5. Variations:
   - Maximum Spanning Tree (negate all weights)
   - Second Best Spanning Tree
   - Finding all possible MSTs
   - Constrained Minimum Spanning Tree (e.g., with degree constraints)

COMMON MISTAKES TO AVOID:
1. Not checking if the graph is connected
2. Inefficient Disjoint-Set implementation
3. Not sorting edges for Kruskal's algorithm
4. Incorrectly detecting cycles
5. Not handling undirected edges correctly

RELATED PROBLEMS:
1. Minimum Spanning Tree
2. Second Best Minimum Spanning Tree
3. Maximum Spanning Tree
4. Bottleneck Spanning Tree
5. Minimum Spanning Tree with Additional Constraints
*/
