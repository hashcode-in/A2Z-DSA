/*
PROBLEM: Most Stones Removed with Same Row or Column
DIFFICULTY: Medium
COMPANIES: Amazon, Google, Microsoft
LEETCODE: https://leetcode.com/problems/most-stones-removed-with-same-row-or-column/

PROBLEM STATEMENT:
On a 2D plane, we place n stones at some integer coordinate points. Each coordinate point may have at most one stone.

A stone can be removed if it shares either the same row or the same column as another stone that has not been removed.

Given an array stones of length n where stones[i] = [x_i, y_i] represents the location of the ith stone, return the largest possible number of stones that can be removed.

Example 1:
Input: stones = [[0,0],[0,1],[1,0],[1,2],[2,1],[2,2]]
Output: 5
Explanation: One way to remove 5 stones is as follows:
1. Remove stone [2,2] because it shares the same row as [2,1]
2. Remove stone [2,1] because it shares the same row as [2,0]
3. Remove stone [1,2] because it shares the same row as [1,0]
4. Remove stone [1,0] because it shares the same row as [0,0]
5. Remove stone [0,1] because it shares the same row as [0,0]
Stone [0,0] cannot be removed because it does not share a row/column with another stone still in the plane.

Example 2:
Input: stones = [[0,0],[0,2],[1,1],[2,0],[2,2]]
Output: 3
Explanation: One way to remove 3 stones is as follows:
1. Remove stone [2,2] because it shares the same row as [2,0]
2. Remove stone [2,0] because it shares the same column as [0,0]
3. Remove stone [0,2] because it shares the same row as [0,0]
Stone [0,0] and [1,1] cannot be removed because they do not share a row/column with another stone still in the plane.

APPROACH & INTUITION:
This problem can be solved using the concept of connected components in a graph:

1. We can think of this problem as a graph where each stone is a node. Two stones are connected if they share the same row or column.
2. For each connected component, we can remove all stones except one (which acts as the root of the component).
3. Therefore, the maximum number of stones we can remove equals the total number of stones minus the number of connected components.

To find the connected components, we can use a Disjoint Set (Union-Find) data structure:
1. Initially, each stone is in its own set.
2. For each pair of stones, if they share the same row or column, union their sets.
3. After processing all stones, count the number of distinct sets (connected components).
4. The answer is n - (number of connected components).

An alternative approach is to use a different representation of the graph:
1. Instead of considering each stone as a node, we can consider each row and column as a node.
2. A stone at position (i, j) connects row i and column j.
3. With this representation, the connected components will be different, but the logic remains the same.

TIME COMPLEXITY:
- Time Complexity: O(n²) where n is the number of stones, as we need to check each pair of stones
- Space Complexity: O(n) for the disjoint set data structure

SDE II INTERVIEW FOCUS:
- Translating a geometric problem into a graph problem
- Understanding the concept of connected components
- Applying Union-Find data structure efficiently
- Handling different representations of the graph
*/

#include <bits/stdc++.h>
using namespace std;

class MostStonesRemoved {
private:
    // Disjoint Set (Union-Find) data structure
    class DisjointSet {
    private:
        unordered_map<int, int> parent;
        unordered_map<int, int> rank;
        
    public:
        // Initialize a new set with element x as its own parent
        void makeSet(int x) {
            if (parent.find(x) == parent.end()) {
                parent[x] = x;
                rank[x] = 0;
            }
        }
        
        // Find the representative (or root) of the set that includes x
        int find(int x) {
            if (parent[x] != x) {
                parent[x] = find(parent[x]); // Path compression
            }
            return parent[x];
        }
        
        // Union by rank: Attach smaller rank tree under root of higher rank tree
        void unionSets(int x, int y) {
            int rootX = find(x);
            int rootY = find(y);
            
            if (rootX == rootY) {
                return; // Already in the same set
            }
            
            // Union by rank
            if (rank[rootX] < rank[rootY]) {
                parent[rootX] = rootY;
            } else if (rank[rootX] > rank[rootY]) {
                parent[rootY] = rootX;
            } else {
                parent[rootY] = rootX;
                rank[rootX]++;
            }
        }
        
        // Count the number of distinct sets
        int countComponents() {
            unordered_set<int> roots;
            for (const auto& [key, _] : parent) {
                roots.insert(find(key));
            }
            return roots.size();
        }
        
        // Get the size of the disjoint set
        int size() const {
            return parent.size();
        }
    };
    
public:
    // APPROACH 1: Using Disjoint Set with Stone-to-Stone Connections
    static int removeStones(vector<vector<int>>& stones) {
        int n = stones.size();
        DisjointSet ds;
        
        // Initialize each stone as its own set
        for (int i = 0; i < n; i++) {
            ds.makeSet(i);
        }
        
        // Union stones that share the same row or column
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (stones[i][0] == stones[j][0] || stones[i][1] == stones[j][1]) {
                    ds.unionSets(i, j);
                }
            }
        }
        
        // Calculate the maximum number of stones that can be removed
        int connectedComponents = ds.countComponents();
        return n - connectedComponents;
    }
    
    // APPROACH 2: Using Disjoint Set with Row-Column Encoding
    static int removeStonesOptimized(vector<vector<int>>& stones) {
        DisjointSet ds;
        
        // The idea is to use a different representation:
        // For each stone at position (r, c), connect row r with column c+10000
        // This avoids collision between row and column indices
        for (const auto& stone : stones) {
            int row = stone[0];
            int col = stone[1] + 10000; // Offset column indices to avoid collision
            
            ds.makeSet(row);
            ds.makeSet(col);
            ds.unionSets(row, col);
        }
        
        // The number of connected components equals the number of rows + columns - # of connected components
        // But we don't need to calculate that directly
        
        // The number of stones that can be removed equals the total stones minus the number of connected components
        return stones.size() - ds.countComponents();
    }
    
    // APPROACH 3: Using DFS
    static int removeStonesDFS(vector<vector<int>>& stones) {
        int n = stones.size();
        
        // Build adjacency list
        vector<vector<int>> graph(n);
        
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (stones[i][0] == stones[j][0] || stones[i][1] == stones[j][1]) {
                    graph[i].push_back(j);
                    graph[j].push_back(i);
                }
            }
        }
        
        // DFS to find connected components
        vector<bool> visited(n, false);
        int connectedComponents = 0;
        
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                connectedComponents++;
                dfs(graph, visited, i);
            }
        }
        
        // Calculate the maximum number of stones that can be removed
        return n - connectedComponents;
    }
    
    // Helper function for DFS approach
    static void dfs(const vector<vector<int>>& graph, vector<bool>& visited, int node) {
        visited[node] = true;
        
        for (int neighbor : graph[node]) {
            if (!visited[neighbor]) {
                dfs(graph, visited, neighbor);
            }
        }
    }
    
    // VARIATION 1: Count the number of stones that must remain (can't be removed)
    static int stonesRemaining(vector<vector<int>>& stones) {
        DisjointSet ds;
        
        // Initialize each stone as its own set
        for (int i = 0; i < stones.size(); i++) {
            ds.makeSet(i);
        }
        
        // Union stones that share the same row or column
        for (int i = 0; i < stones.size(); i++) {
            for (int j = i + 1; j < stones.size(); j++) {
                if (stones[i][0] == stones[j][0] || stones[i][1] == stones[j][1]) {
                    ds.unionSets(i, j);
                }
            }
        }
        
        // Count the number of connected components
        return ds.countComponents();
    }
    
    // VARIATION 2: Find which specific stones can be removed
    static vector<int> removableStonesIndices(vector<vector<int>>& stones) {
        int n = stones.size();
        DisjointSet ds;
        
        // Initialize each stone as its own set
        for (int i = 0; i < n; i++) {
            ds.makeSet(i);
        }
        
        // Union stones that share the same row or column
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (stones[i][0] == stones[j][0] || stones[i][1] == stones[j][1]) {
                    ds.unionSets(i, j);
                }
            }
        }
        
        // Find the root of each connected component
        unordered_map<int, int> rootToStone;
        for (int i = 0; i < n; i++) {
            int root = ds.find(i);
            rootToStone[root] = i; // Keep the last stone of each component
        }
        
        // Stones that can be removed are those that are not the root of a component
        vector<int> removableIndices;
        for (int i = 0; i < n; i++) {
            int root = ds.find(i);
            if (rootToStone[root] != i) {
                removableIndices.push_back(i);
            }
        }
        
        return removableIndices;
    }
    
    // VARIATION 3: Find if it's possible to remove exactly k stones
    static bool canRemoveExactlyK(vector<vector<int>>& stones, int k) {
        int n = stones.size();
        DisjointSet ds;
        
        // Initialize each stone as its own set
        for (int i = 0; i < n; i++) {
            ds.makeSet(i);
        }
        
        // Union stones that share the same row or column
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (stones[i][0] == stones[j][0] || stones[i][1] == stones[j][1]) {
                    ds.unionSets(i, j);
                }
            }
        }
        
        // Count the number of connected components
        int connectedComponents = ds.countComponents();
        
        // Maximum number of stones that can be removed
        int maxRemovable = n - connectedComponents;
        
        // Check if k is a valid number of stones to remove
        return k <= maxRemovable;
    }
};

// Test cases
int main() {
    cout << "=== MOST STONES REMOVED WITH SAME ROW OR COLUMN ===\n\n";
    
    // Test Case 1: Basic example
    cout << "Test Case 1: Basic example\n";
    vector<vector<int>> stones1 = {{0, 0}, {0, 1}, {1, 0}, {1, 2}, {2, 1}, {2, 2}};
    
    cout << "Stones positions: ";
    for (const auto& stone : stones1) {
        cout << "(" << stone[0] << "," << stone[1] << ") ";
    }
    cout << endl;
    
    int result1_unionFind = MostStonesRemoved::removeStones(stones1);
    int result1_optimized = MostStonesRemoved::removeStonesOptimized(stones1);
    int result1_dfs = MostStonesRemoved::removeStonesDFS(stones1);
    
    cout << "Maximum stones removable (Union-Find): " << result1_unionFind << endl;
    cout << "Maximum stones removable (Optimized): " << result1_optimized << endl;
    cout << "Maximum stones removable (DFS): " << result1_dfs << endl;
    
    // Test Case 2: Another example
    cout << "\nTest Case 2: Another example\n";
    vector<vector<int>> stones2 = {{0, 0}, {0, 2}, {1, 1}, {2, 0}, {2, 2}};
    
    cout << "Stones positions: ";
    for (const auto& stone : stones2) {
        cout << "(" << stone[0] << "," << stone[1] << ") ";
    }
    cout << endl;
    
    int result2 = MostStonesRemoved::removeStones(stones2);
    cout << "Maximum stones removable: " << result2 << endl;
    
    // Test Case 3: Count stones that must remain
    cout << "\nTest Case 3: Count stones that must remain\n";
    vector<vector<int>> stones3 = {{0, 0}, {0, 1}, {1, 0}, {1, 2}, {2, 1}, {2, 2}};
    
    cout << "Stones positions: ";
    for (const auto& stone : stones3) {
        cout << "(" << stone[0] << "," << stone[1] << ") ";
    }
    cout << endl;
    
    int remaining3 = MostStonesRemoved::stonesRemaining(stones3);
    cout << "Number of stones that must remain: " << remaining3 << endl;
    
    // Test Case 4: Find removable stones indices
    cout << "\nTest Case 4: Find removable stones indices\n";
    vector<vector<int>> stones4 = {{0, 0}, {0, 1}, {1, 0}, {1, 1}};
    
    cout << "Stones positions: ";
    for (const auto& stone : stones4) {
        cout << "(" << stone[0] << "," << stone[1] << ") ";
    }
    cout << endl;
    
    vector<int> removableIndices4 = MostStonesRemoved::removableStonesIndices(stones4);
    cout << "Indices of stones that can be removed: ";
    for (int index : removableIndices4) {
        cout << index << " ";
    }
    cout << endl;
    
    // Test Case 5: Check if k stones can be removed
    cout << "\nTest Case 5: Check if k stones can be removed\n";
    vector<vector<int>> stones5 = {{0, 0}, {0, 1}, {1, 0}, {1, 2}, {2, 1}, {2, 2}};
    int k5 = 4;
    
    cout << "Stones positions: ";
    for (const auto& stone : stones5) {
        cout << "(" << stone[0] << "," << stone[1] << ") ";
    }
    cout << endl;
    
    bool canRemove5 = MostStonesRemoved::canRemoveExactlyK(stones5, k5);
    cout << "Can remove exactly " << k5 << " stones? " << (canRemove5 ? "Yes" : "No") << endl;
    
    int k5_2 = 6;
    bool canRemove5_2 = MostStonesRemoved::canRemoveExactlyK(stones5, k5_2);
    cout << "Can remove exactly " << k5_2 << " stones? " << (canRemove5_2 ? "Yes" : "No") << endl;
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Problem Insight:
   - Understanding the key insight: stones in the same row/column form a connected component
   - Recognizing that for each connected component, all stones except one can be removed
   - Translating the geometric problem into a graph problem

2. Algorithm Selection:
   - Union-Find vs DFS for finding connected components
   - Different ways to represent the graph (stone-to-stone vs row-column encoding)
   - Time and space complexity differences

3. Implementation Details:
   - Efficient implementation of Disjoint Set data structure
   - Proper encoding of row and column indices to avoid collisions
   - Optimizations to reduce time complexity

4. Edge Cases:
   - No stones on the plane
   - All stones in different rows and columns (each stone is its own component)
   - All stones in the same row or column (single connected component)

5. Extensions:
   - Finding which specific stones can be removed
   - Determining if a specific number of stones can be removed
   - Optimizing the removal order for specific constraints

COMMON MISTAKES TO AVOID:
1. Not recognizing the connection to graph theory and connected components
2. Incorrectly connecting stones (only connect if they share the same row or column)
3. Inefficient implementation leading to O(n³) time complexity
4. Not handling the case where all stones are isolated (no connections)
5. Assuming a greedy removal strategy is optimal without proof

RELATED PROBLEMS:
1. Number of Islands
2. Friend Circles
3. Redundant Connection
4. Accounts Merge
5. Similar String Groups
*/
