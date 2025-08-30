/*
PROBLEM: Disjoint Set (Union by Rank)
DIFFICULTY: Medium
COMPANIES: Amazon, Google, Microsoft, Facebook
LEETCODE: No direct problem, but used in many graph algorithms

PROBLEM STATEMENT:
A Disjoint-Set data structure (also called Union-Find) is a data structure that keeps track of a set of elements partitioned into several disjoint (non-overlapping) subsets. It provides near-constant-time operations to add new sets, merge existing sets, and determine whether elements are in the same set.

Implement a Disjoint-Set data structure with the following operations:
1. MakeSet(x): Creates a new set containing only element x
2. Find(x): Returns the representative (or root) of the set containing element x
3. Union(x, y): Merges the sets containing elements x and y

In this implementation, we'll use the "Union by Rank" optimization where we attach the smaller tree to the root of the larger tree, which helps keep the tree relatively balanced.

Example:
DisjointSet ds(5);
ds.unionSets(0, 2);
ds.unionSets(4, 2);
ds.unionSets(3, 1);
ds.find(4); // Returns 0, as 4 is in the same set as 0 and 2
ds.find(3); // Returns 3, as 3 is in a different set

APPROACH & INTUITION:
The Disjoint-Set data structure has three main operations:

1. MakeSet: Initialize each element as a separate set with itself as the representative.
   - Time Complexity: O(1)

2. Find: Determine which set an element belongs to by finding the representative of that set.
   - Naively, this would involve following parent pointers until we reach the root.
   - With path compression, we make every node we visit point directly to the root, which helps with future operations.
   - Time Complexity: O(α(n)) amortized, where α is the inverse Ackermann function (effectively constant time)

3. Union: Merge two sets together by setting one's representative as the parent of the other's representative.
   - With union by rank, we attach the tree with smaller rank to the tree with larger rank to minimize the height.
   - If both trees have the same rank, we arbitrarily choose one as the parent and increment its rank.
   - Time Complexity: O(α(n)) amortized

The combination of path compression and union by rank gives the Disjoint-Set data structure its near-constant time complexity for all operations.

TIME COMPLEXITY: 
- MakeSet: O(1)
- Find: O(α(n)) amortized, effectively O(1)
- Union: O(α(n)) amortized, effectively O(1)

SPACE COMPLEXITY: O(n) for storing the parent and rank arrays

SDE II INTERVIEW FOCUS:
- Understanding the concept of disjoint sets and their applications
- Implementing efficient Find with path compression
- Implementing efficient Union with rank optimization
- Analyzing the time complexity with these optimizations
*/

#include <bits/stdc++.h>
using namespace std;

class DisjointSetUnionByRank {
private:
    vector<int> parent;
    vector<int> rank;
    
public:
    // Initialize n elements with their own parent (n disjoint sets)
    DisjointSetUnionByRank(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        
        // Each element is initially its own parent
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }
    
    // Find the representative (or root) of the set that includes element x
    // Uses Path Compression technique
    int find(int x) {
        // If x is not the parent of itself, then find the parent of x recursively
        if (parent[x] != x) {
            // Path compression: Make every examined node point directly to the root
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }
    
    // Iterative implementation of Find with path compression
    int findIterative(int x) {
        // Find the root of the set containing x
        int root = x;
        while (root != parent[root]) {
            root = parent[root];
        }
        
        // Path compression: Make every examined node point directly to the root
        while (x != root) {
            int nextParent = parent[x];
            parent[x] = root;
            x = nextParent;
        }
        
        return root;
    }
    
    // Union by Rank: Attach smaller rank tree under root of higher rank tree
    void unionSets(int x, int y) {
        // Find the representatives (or roots) of the sets x and y
        int rootX = find(x);
        int rootY = find(y);
        
        // If they're already in the same set, do nothing
        if (rootX == rootY) {
            return;
        }
        
        // Make the root of the smaller rank tree point to the root of the higher rank tree
        if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        } else if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        } else {
            // If ranks are the same, make one as the root and increment its rank
            parent[rootY] = rootX;
            rank[rootX]++;
        }
    }
    
    // Check if two elements are in the same set
    bool areInSameSet(int x, int y) {
        return find(x) == find(y);
    }
    
    // Get the number of disjoint sets
    int countSets() {
        int count = 0;
        for (int i = 0; i < parent.size(); i++) {
            if (parent[i] == i) {
                count++;
            }
        }
        return count;
    }
    
    // Get all elements in the same set as x
    vector<int> getSetElements(int x) {
        int rootX = find(x);
        vector<int> elements;
        
        for (int i = 0; i < parent.size(); i++) {
            if (find(i) == rootX) {
                elements.push_back(i);
            }
        }
        
        return elements;
    }
    
    // Print all sets
    void printSets() {
        unordered_map<int, vector<int>> sets;
        
        for (int i = 0; i < parent.size(); i++) {
            sets[find(i)].push_back(i);
        }
        
        cout << "Number of disjoint sets: " << sets.size() << endl;
        for (const auto& [root, elements] : sets) {
            cout << "Set with root " << root << ": ";
            for (int element : elements) {
                cout << element << " ";
            }
            cout << endl;
        }
    }
};

// Applications and examples
class DisjointSetApplications {
public:
    // VARIATION 1: Find the number of connected components in an undirected graph
    static int countConnectedComponents(int n, vector<pair<int, int>>& edges) {
        DisjointSetUnionByRank ds(n);
        
        // Perform union for each edge
        for (const auto& [u, v] : edges) {
            ds.unionSets(u, v);
        }
        
        // Count the number of disjoint sets (connected components)
        return ds.countSets();
    }
    
    // VARIATION 2: Check if adding an edge creates a cycle in an undirected graph
    static bool willCreateCycle(int n, vector<pair<int, int>>& existingEdges, pair<int, int> newEdge) {
        DisjointSetUnionByRank ds(n);
        
        // Perform union for each existing edge
        for (const auto& [u, v] : existingEdges) {
            ds.unionSets(u, v);
        }
        
        // Check if the new edge will create a cycle
        // If the endpoints are already in the same set, adding this edge will create a cycle
        return ds.areInSameSet(newEdge.first, newEdge.second);
    }
    
    // VARIATION 3: Implement Kruskal's algorithm for Minimum Spanning Tree
    static vector<pair<int, int>> kruskalMST(int n, vector<tuple<int, int, int>>& edges) {
        DisjointSetUnionByRank ds(n);
        
        // Sort edges by weight in non-decreasing order
        sort(edges.begin(), edges.end(), [](const auto& a, const auto& b) {
            return get<2>(a) < get<2>(b);
        });
        
        vector<pair<int, int>> mstEdges;
        
        // Process edges in order of increasing weight
        for (const auto& [u, v, weight] : edges) {
            // If including this edge doesn't create a cycle, add it to the MST
            if (!ds.areInSameSet(u, v)) {
                ds.unionSets(u, v);
                mstEdges.push_back({u, v});
            }
        }
        
        return mstEdges;
    }
    
    // VARIATION 4: Find if a graph is a valid tree
    // A graph is a valid tree if it is connected and has no cycles
    static bool isValidTree(int n, vector<pair<int, int>>& edges) {
        // A tree with n nodes must have exactly n-1 edges
        if (edges.size() != n - 1) {
            return false;
        }
        
        DisjointSetUnionByRank ds(n);
        
        // Perform union for each edge
        for (const auto& [u, v] : edges) {
            // If the edge creates a cycle, it's not a valid tree
            if (ds.areInSameSet(u, v)) {
                return false;
            }
            ds.unionSets(u, v);
        }
        
        // Check if the graph is connected (all vertices are in the same set)
        return ds.countSets() == 1;
    }
    
    // VARIATION 5: Detect and find all bridges in a graph
    // A bridge is an edge whose removal increases the number of connected components
    static vector<pair<int, int>> findBridges(int n, vector<pair<int, int>>& edges) {
        vector<pair<int, int>> bridges;
        
        // Check each edge if it's a bridge
        for (int i = 0; i < edges.size(); i++) {
            // Create a graph without the current edge
            vector<pair<int, int>> remainingEdges;
            for (int j = 0; j < edges.size(); j++) {
                if (i != j) {
                    remainingEdges.push_back(edges[j]);
                }
            }
            
            // Count connected components before and after removing the edge
            int originalComponents = countConnectedComponents(n, edges);
            int newComponents = countConnectedComponents(n, remainingEdges);
            
            // If removing the edge increases the number of connected components, it's a bridge
            if (newComponents > originalComponents) {
                bridges.push_back(edges[i]);
            }
        }
        
        return bridges;
    }
};

// Performance evaluation
class DisjointSetPerformance {
public:
    // Measure the performance of Find operation
    static void measureFindPerformance(int n, int operations) {
        DisjointSetUnionByRank ds(n);
        
        // Create a worst-case scenario for Find (linear chain)
        for (int i = 0; i < n - 1; i++) {
            // This creates a linear chain without using union by rank
            ds.unionSets(i, i + 1);
        }
        
        // Measure time for Find operations
        auto start = chrono::high_resolution_clock::now();
        
        for (int i = 0; i < operations; i++) {
            ds.find(n - 1); // Find the last element (deepest in the tree)
        }
        
        auto end = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
        
        cout << "Time taken for " << operations << " Find operations: "
             << duration.count() << " microseconds" << endl;
    }
    
    // Measure the performance of Union operation
    static void measureUnionPerformance(int n, int operations) {
        DisjointSetUnionByRank ds(n);
        
        // Measure time for Union operations
        auto start = chrono::high_resolution_clock::now();
        
        for (int i = 0; i < operations && i + 1 < n; i++) {
            ds.unionSets(i, i + 1);
        }
        
        auto end = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
        
        cout << "Time taken for " << operations << " Union operations: "
             << duration.count() << " microseconds" << endl;
    }
    
    // Compare recursive and iterative Find implementations
    static void compareFinds(int n, int operations) {
        DisjointSetUnionByRank ds(n);
        
        // Create a worst-case scenario for Find (linear chain)
        for (int i = 0; i < n - 1; i++) {
            // This creates a linear chain without using union by rank
            ds.unionSets(i, i + 1);
        }
        
        // Measure time for recursive Find
        auto start1 = chrono::high_resolution_clock::now();
        
        for (int i = 0; i < operations; i++) {
            ds.find(n - 1);
        }
        
        auto end1 = chrono::high_resolution_clock::now();
        auto duration1 = chrono::duration_cast<chrono::microseconds>(end1 - start1);
        
        // Measure time for iterative Find
        auto start2 = chrono::high_resolution_clock::now();
        
        for (int i = 0; i < operations; i++) {
            ds.findIterative(n - 1);
        }
        
        auto end2 = chrono::high_resolution_clock::now();
        auto duration2 = chrono::duration_cast<chrono::microseconds>(end2 - start2);
        
        cout << "Time taken for " << operations << " recursive Find operations: "
             << duration1.count() << " microseconds" << endl;
        cout << "Time taken for " << operations << " iterative Find operations: "
             << duration2.count() << " microseconds" << endl;
    }
};

int main() {
    cout << "=== DISJOINT SET (UNION BY RANK) ===\n\n";
    
    // Test Case 1: Basic operations
    cout << "Test Case 1: Basic operations\n";
    DisjointSetUnionByRank ds1(5);
    
    cout << "Initial sets:\n";
    ds1.printSets();
    
    cout << "\nAfter Union(0, 2):\n";
    ds1.unionSets(0, 2);
    ds1.printSets();
    
    cout << "\nAfter Union(4, 2):\n";
    ds1.unionSets(4, 2);
    ds1.printSets();
    
    cout << "\nAfter Union(3, 1):\n";
    ds1.unionSets(3, 1);
    ds1.printSets();
    
    cout << "\nFind(4): " << ds1.find(4) << endl;
    cout << "Find(3): " << ds1.find(3) << endl;
    
    cout << "\nAre 0 and 4 in the same set? " << (ds1.areInSameSet(0, 4) ? "Yes" : "No") << endl;
    cout << "Are 1 and 0 in the same set? " << (ds1.areInSameSet(1, 0) ? "Yes" : "No") << endl;
    
    // Test Case 2: Connected components in a graph
    cout << "\nTest Case 2: Connected components in a graph\n";
    vector<pair<int, int>> edges2 = {
        {0, 1}, {1, 2}, {3, 4}, {5, 6}, {6, 7}, {8, 9}
    };
    int n2 = 10;
    
    cout << "Graph with " << n2 << " vertices and the following edges:\n";
    for (const auto& [u, v] : edges2) {
        cout << u << " -- " << v << endl;
    }
    
    int components2 = DisjointSetApplications::countConnectedComponents(n2, edges2);
    cout << "Number of connected components: " << components2 << endl;
    
    // Test Case 3: Cycle detection
    cout << "\nTest Case 3: Cycle detection\n";
    vector<pair<int, int>> edges3 = {
        {0, 1}, {1, 2}, {3, 4}
    };
    int n3 = 5;
    
    cout << "Graph with " << n3 << " vertices and the following edges:\n";
    for (const auto& [u, v] : edges3) {
        cout << u << " -- " << v << endl;
    }
    
    pair<int, int> newEdge3_1 = {0, 2};
    cout << "Will adding edge (" << newEdge3_1.first << ", " << newEdge3_1.second 
         << ") create a cycle? " << (DisjointSetApplications::willCreateCycle(n3, edges3, newEdge3_1) ? "Yes" : "No") << endl;
    
    pair<int, int> newEdge3_2 = {2, 4};
    cout << "Will adding edge (" << newEdge3_2.first << ", " << newEdge3_2.second 
         << ") create a cycle? " << (DisjointSetApplications::willCreateCycle(n3, edges3, newEdge3_2) ? "Yes" : "No") << endl;
    
    // Test Case 4: Kruskal's algorithm for MST
    cout << "\nTest Case 4: Kruskal's algorithm for MST\n";
    vector<tuple<int, int, int>> edges4 = {
        {0, 1, 10}, {0, 2, 6}, {0, 3, 5}, {1, 3, 15}, {2, 3, 4}
    };
    int n4 = 4;
    
    cout << "Graph with " << n4 << " vertices and the following weighted edges:\n";
    for (const auto& [u, v, w] : edges4) {
        cout << u << " -- " << v << " (weight: " << w << ")" << endl;
    }
    
    vector<pair<int, int>> mstEdges4 = DisjointSetApplications::kruskalMST(n4, edges4);
    cout << "Edges in the Minimum Spanning Tree:\n";
    for (const auto& [u, v] : mstEdges4) {
        cout << u << " -- " << v << endl;
    }
    
    // Test Case 5: Valid tree check
    cout << "\nTest Case 5: Valid tree check\n";
    vector<pair<int, int>> edges5_1 = {
        {0, 1}, {0, 2}, {0, 3}, {1, 4}
    };
    int n5 = 5;
    
    cout << "Graph 1 with " << n5 << " vertices and the following edges:\n";
    for (const auto& [u, v] : edges5_1) {
        cout << u << " -- " << v << endl;
    }
    
    bool isTree5_1 = DisjointSetApplications::isValidTree(n5, edges5_1);
    cout << "Is Graph 1 a valid tree? " << (isTree5_1 ? "Yes" : "No") << endl;
    
    vector<pair<int, int>> edges5_2 = {
        {0, 1}, {0, 2}, {1, 2}, {2, 3}
    };
    
    cout << "\nGraph 2 with " << n5 << " vertices and the following edges:\n";
    for (const auto& [u, v] : edges5_2) {
        cout << u << " -- " << v << endl;
    }
    
    bool isTree5_2 = DisjointSetApplications::isValidTree(n5, edges5_2);
    cout << "Is Graph 2 a valid tree? " << (isTree5_2 ? "Yes" : "No") << endl;
    
    // Test Case 6: Performance measurements
    cout << "\nTest Case 6: Performance measurements\n";
    
    int n6 = 10000;
    int operations6 = 100000;
    
    cout << "Measuring performance with " << n6 << " elements and " << operations6 << " operations...\n";
    DisjointSetPerformance::measureFindPerformance(n6, operations6);
    DisjointSetPerformance::measureUnionPerformance(n6, operations6);
    DisjointSetPerformance::compareFinds(n6, operations6);
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Union-Find Operations:
   - Path compression in Find operation
   - Union by rank optimization
   - Time complexity analysis with and without optimizations

2. Applications:
   - Connected components in graphs
   - Cycle detection
   - Minimum Spanning Tree (Kruskal's algorithm)
   - Valid tree verification
   - Bridge finding

3. Implementation Details:
   - Recursive vs iterative Find operation
   - Rank vs size for union optimization
   - Data structure choices (array vs vector vs maps)

4. Performance Considerations:
   - Impact of path compression
   - Impact of union by rank
   - Analysis of inverse Ackermann function
   - Real-world performance measurements

5. Advanced Topics:
   - Weighted union-find
   - Union-find with deletion
   - Dynamic connectivity problem
   - Parallel implementations

COMMON MISTAKES TO AVOID:
1. Not implementing path compression in Find operation
2. Incorrectly updating ranks during Union
3. Not checking if elements are already in the same set before union
4. Inefficient Find operation (not using path compression)
5. Using inefficient data structures for parent and rank arrays

RELATED PROBLEMS:
1. Redundant Connection (LeetCode 684)
2. Number of Connected Components in an Undirected Graph (LeetCode 323)
3. Graph Valid Tree (LeetCode 261)
4. Accounts Merge (LeetCode 721)
5. Regions Cut By Slashes (LeetCode 959)
*/
