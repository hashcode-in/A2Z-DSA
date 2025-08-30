/*
PROBLEM: Disjoint Set (Union by Size)
DIFFICULTY: Medium
COMPANIES: Amazon, Google, Microsoft, Facebook
LEETCODE: No direct problem, but used in many graph algorithms

PROBLEM STATEMENT:
A Disjoint-Set data structure (also called Union-Find) is a data structure that keeps track of a set of elements partitioned into several disjoint (non-overlapping) subsets. It provides near-constant-time operations to add new sets, merge existing sets, and determine whether elements are in the same set.

Implement a Disjoint-Set data structure with the following operations:
1. MakeSet(x): Creates a new set containing only element x
2. Find(x): Returns the representative (or root) of the set containing element x
3. Union(x, y): Merges the sets containing elements x and y

In this implementation, we'll use the "Union by Size" optimization where we attach the smaller tree (by number of nodes) to the root of the larger tree, which helps keep the tree relatively balanced.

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
   - With union by size, we attach the tree with smaller size to the tree with larger size to minimize the height.
   - The size of a tree is the number of nodes in it.
   - Time Complexity: O(α(n)) amortized

The key difference between "Union by Rank" and "Union by Size":
- Union by Rank uses the height (rank) of the tree as the criterion for merging.
- Union by Size uses the number of nodes (size) in the tree as the criterion.

Both provide the same asymptotic time complexity, but Union by Size is sometimes more intuitive and can be more efficient in practice for certain applications.

TIME COMPLEXITY: 
- MakeSet: O(1)
- Find: O(α(n)) amortized, effectively O(1)
- Union: O(α(n)) amortized, effectively O(1)

SPACE COMPLEXITY: O(n) for storing the parent and size arrays

SDE II INTERVIEW FOCUS:
- Understanding the concept of disjoint sets and their applications
- Implementing efficient Find with path compression
- Implementing efficient Union with size optimization
- Comparing Union by Rank vs Union by Size
*/

#include <bits/stdc++.h>
using namespace std;

class DisjointSetUnionBySize {
private:
    vector<int> parent;
    vector<int> size;
    
public:
    // Initialize n elements with their own parent (n disjoint sets)
    DisjointSetUnionBySize(int n) {
        parent.resize(n);
        size.resize(n, 1); // Each set initially has size 1
        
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
    
    // Union by Size: Attach smaller size tree under root of larger size tree
    void unionSets(int x, int y) {
        // Find the representatives (or roots) of the sets x and y
        int rootX = find(x);
        int rootY = find(y);
        
        // If they're already in the same set, do nothing
        if (rootX == rootY) {
            return;
        }
        
        // Make the root of the smaller size tree point to the root of the larger size tree
        if (size[rootX] < size[rootY]) {
            parent[rootX] = rootY;
            size[rootY] += size[rootX]; // Update size of the combined set
        } else {
            parent[rootY] = rootX;
            size[rootX] += size[rootY]; // Update size of the combined set
        }
    }
    
    // Get the size of the set containing element x
    int getSetSize(int x) {
        int root = find(x);
        return size[root];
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
            cout << "Set with root " << root << " (size " << size[root] << "): ";
            for (int element : elements) {
                cout << element << " ";
            }
            cout << endl;
        }
    }
};

// Applications of Disjoint Set with Union by Size
class DisjointSetApplications {
public:
    // VARIATION 1: Find the largest connected component in an undirected graph
    static pair<int, vector<int>> largestConnectedComponent(int n, vector<pair<int, int>>& edges) {
        DisjointSetUnionBySize ds(n);
        
        // Perform union for each edge
        for (const auto& [u, v] : edges) {
            ds.unionSets(u, v);
        }
        
        // Find the root with the largest size
        int maxSize = 0;
        int maxRoot = -1;
        
        for (int i = 0; i < n; i++) {
            if (ds.find(i) == i) { // If i is a root
                int componentSize = ds.getSetSize(i);
                if (componentSize > maxSize) {
                    maxSize = componentSize;
                    maxRoot = i;
                }
            }
        }
        
        // Get all elements in the largest component
        vector<int> largestComponent = ds.getSetElements(maxRoot);
        
        return {maxSize, largestComponent};
    }
    
    // VARIATION 2: Implement friends connection in a social network
    // Returns groups of friends after processing friend connections
    static vector<vector<int>> friendGroups(int n, vector<pair<int, int>>& friendships) {
        DisjointSetUnionBySize ds(n);
        
        // Process each friendship as a union operation
        for (const auto& [person1, person2] : friendships) {
            ds.unionSets(person1, person2);
        }
        
        // Group people by their representative (root)
        unordered_map<int, vector<int>> groups;
        
        for (int i = 0; i < n; i++) {
            groups[ds.find(i)].push_back(i);
        }
        
        // Convert to vector of groups
        vector<vector<int>> result;
        for (const auto& [root, members] : groups) {
            result.push_back(members);
        }
        
        return result;
    }
    
    // VARIATION 3: Check if a graph becomes connected after adding a specific edge
    static bool becomesConnected(int n, vector<pair<int, int>>& existingEdges, pair<int, int> newEdge) {
        DisjointSetUnionBySize ds(n);
        
        // Process existing edges
        for (const auto& [u, v] : existingEdges) {
            ds.unionSets(u, v);
        }
        
        // Check if adding the new edge connects different components
        int rootU = ds.find(newEdge.first);
        int rootV = ds.find(newEdge.second);
        
        // If the endpoints are already in the same component, adding this edge doesn't change connectivity
        if (rootU == rootV) {
            return false;
        }
        
        // Simulate adding the edge
        ds.unionSets(newEdge.first, newEdge.second);
        
        // Check if the graph is now connected (has exactly one component)
        return ds.countSets() == 1;
    }
    
    // VARIATION 4: Count the number of islands in a grid
    // Given a grid where 1 represents land and 0 represents water
    static int countIslands(vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) {
            return 0;
        }
        
        int rows = grid.size();
        int cols = grid[0].size();
        
        // Initialize disjoint set
        DisjointSetUnionBySize ds(rows * cols);
        
        // Direction arrays for 4 adjacent cells
        int dx[] = {-1, 0, 1, 0};
        int dy[] = {0, 1, 0, -1};
        
        // Mark water cells as visited
        vector<bool> isLand(rows * cols, false);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (grid[i][j] == 1) {
                    isLand[i * cols + j] = true;
                }
            }
        }
        
        // Union adjacent land cells
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (grid[i][j] == 1) {
                    // Check all 4 adjacent cells
                    for (int dir = 0; dir < 4; dir++) {
                        int ni = i + dx[dir];
                        int nj = j + dy[dir];
                        
                        // Check if the adjacent cell is valid and is land
                        if (ni >= 0 && ni < rows && nj >= 0 && nj < cols && grid[ni][nj] == 1) {
                            ds.unionSets(i * cols + j, ni * cols + nj);
                        }
                    }
                }
            }
        }
        
        // Count the number of disjoint land components
        int islands = 0;
        for (int i = 0; i < rows * cols; i++) {
            if (isLand[i] && ds.find(i) == i) {
                islands++;
            }
        }
        
        return islands;
    }
    
    // VARIATION 5: Detect and handle redundant connections
    // Return edges that can be removed without affecting connectivity
    static vector<pair<int, int>> findRedundantConnections(int n, vector<pair<int, int>>& edges) {
        DisjointSetUnionBySize ds(n);
        vector<pair<int, int>> redundantEdges;
        
        for (const auto& [u, v] : edges) {
            // If adding this edge creates a cycle (endpoints are already connected)
            if (ds.areInSameSet(u, v)) {
                redundantEdges.push_back({u, v});
            } else {
                ds.unionSets(u, v);
            }
        }
        
        return redundantEdges;
    }
};

/*
// Performance comparison of Union by Rank vs Union by Size
// Note: This class is commented out because it requires DisjointSetUnionByRank class
// which is defined in another file (03_disjoint_set_union_by_rank.cpp)
class DisjointSetComparison {
public:
    // Function to compare Union by Rank vs Union by Size
    static void compareUnionStrategies(int n, int operations) {
        cout << "Comparing Union by Rank vs Union by Size for " << n << " elements and " << operations << " operations...\n";
        
        // Initialize both implementations
        DisjointSetUnionBySize dsBySize(n);
        // DisjointSetUnionByRank dsByRank(n); // This class is defined in another file
        
        // Generate random pairs for union operations
        vector<pair<int, int>> unionPairs;
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<> distrib(0, n - 1);
        
        for (int i = 0; i < operations; i++) {
            int u = distrib(gen);
            int v = distrib(gen);
            unionPairs.push_back({u, v});
        }
        
        // Measure time for Union by Size
        auto start1 = chrono::high_resolution_clock::now();
        
        for (const auto& [u, v] : unionPairs) {
            dsBySize.unionSets(u, v);
        }
        
        auto end1 = chrono::high_resolution_clock::now();
        auto duration1 = chrono::duration_cast<chrono::microseconds>(end1 - start1);
        
        cout << "Time taken for Union by Size: " << duration1.count() << " microseconds\n";
        
        // Note: Would normally compare with Union by Rank implementation
        cout << "Note: The actual tree heights and structure would need specific analysis methods,\n";
        cout << "but both Union by Size and Union by Rank provide the same asymptotic guarantees.\n";
    }
};
*/

// Main function with test cases
int main() {
    cout << "=== DISJOINT SET (UNION BY SIZE) ===\n\n";
    
    // Test Case 1: Basic operations
    cout << "Test Case 1: Basic operations\n";
    DisjointSetUnionBySize ds1(5);
    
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
    
    cout << "\nSize of set containing 0: " << ds1.getSetSize(0) << endl;
    cout << "Size of set containing 3: " << ds1.getSetSize(3) << endl;
    
    cout << "\nAre 0 and 4 in the same set? " << (ds1.areInSameSet(0, 4) ? "Yes" : "No") << endl;
    cout << "Are 1 and 0 in the same set? " << (ds1.areInSameSet(1, 0) ? "Yes" : "No") << endl;
    
    // Test Case 2: Largest connected component
    cout << "\nTest Case 2: Largest connected component\n";
    vector<pair<int, int>> edges2 = {
        {0, 1}, {1, 2}, {3, 4}, {4, 5}, {5, 6}, {7, 8}
    };
    int n2 = 9;
    
    cout << "Graph with " << n2 << " vertices and the following edges:\n";
    for (const auto& [u, v] : edges2) {
        cout << u << " -- " << v << endl;
    }
    
    auto [componentSize, componentNodes] = DisjointSetApplications::largestConnectedComponent(n2, edges2);
    cout << "Largest component size: " << componentSize << endl;
    cout << "Nodes in largest component: ";
    for (int node : componentNodes) {
        cout << node << " ";
    }
    cout << endl;
    
    // Test Case 3: Friend groups
    cout << "\nTest Case 3: Friend groups in a social network\n";
    vector<pair<int, int>> friendships3 = {
        {0, 1}, {0, 2}, {3, 4}, {5, 6}, {6, 7}, {8, 9}, {9, 10}, {9, 11}
    };
    int n3 = 12;
    
    cout << "Social network with " << n3 << " people and the following friendships:\n";
    for (const auto& [p1, p2] : friendships3) {
        cout << p1 << " -- " << p2 << endl;
    }
    
    vector<vector<int>> groups3 = DisjointSetApplications::friendGroups(n3, friendships3);
    cout << "Friend groups:\n";
    for (int i = 0; i < groups3.size(); i++) {
        cout << "Group " << i + 1 << ": ";
        for (int person : groups3[i]) {
            cout << person << " ";
        }
        cout << endl;
    }
    
    // Test Case 4: Graph connectivity after adding an edge
    cout << "\nTest Case 4: Graph connectivity after adding an edge\n";
    vector<pair<int, int>> edges4 = {
        {0, 1}, {1, 2}, {3, 4}, {5, 6}
    };
    int n4 = 7;
    
    cout << "Graph with " << n4 << " vertices and the following edges:\n";
    for (const auto& [u, v] : edges4) {
        cout << u << " -- " << v << endl;
    }
    
    pair<int, int> newEdge4_1 = {2, 3};
    cout << "Will adding edge (" << newEdge4_1.first << ", " << newEdge4_1.second 
         << ") make the graph connected? " 
         << (DisjointSetApplications::becomesConnected(n4, edges4, newEdge4_1) ? "Yes" : "No") << endl;
    
    pair<int, int> newEdge4_2 = {0, 5};
    cout << "Will adding edge (" << newEdge4_2.first << ", " << newEdge4_2.second 
         << ") make the graph connected? " 
         << (DisjointSetApplications::becomesConnected(n4, edges4, newEdge4_2) ? "Yes" : "No") << endl;
    
    // Test Case 5: Count islands in a grid
    cout << "\nTest Case 5: Count islands in a grid\n";
    vector<vector<int>> grid5 = {
        {1, 1, 0, 0, 0},
        {1, 1, 0, 0, 0},
        {0, 0, 1, 0, 0},
        {0, 0, 0, 1, 1}
    };
    
    cout << "Grid:\n";
    for (const auto& row : grid5) {
        for (int cell : row) {
            cout << cell << " ";
        }
        cout << endl;
    }
    
    int islands5 = DisjointSetApplications::countIslands(grid5);
    cout << "Number of islands: " << islands5 << endl;
    
    // Test Case 6: Redundant connections
    cout << "\nTest Case 6: Redundant connections\n";
    vector<pair<int, int>> edges6 = {
        {0, 1}, {1, 2}, {2, 3}, {1, 3}, {3, 4}, {0, 4}
    };
    int n6 = 5;
    
    cout << "Graph with " << n6 << " vertices and the following edges:\n";
    for (const auto& [u, v] : edges6) {
        cout << u << " -- " << v << endl;
    }
    
    vector<pair<int, int>> redundantEdges6 = DisjointSetApplications::findRedundantConnections(n6, edges6);
    cout << "Redundant edges (can be removed without affecting connectivity):\n";
    for (const auto& [u, v] : redundantEdges6) {
        cout << u << " -- " << v << endl;
    }
    
    // Performance comparison would go here, but it's commented out 
    // since DisjointSetUnionByRank would need to be available
    /*
    cout << "\nTest Case 7: Performance comparison\n";
    DisjointSetComparison::compareUnionStrategies(10000, 50000);
    */
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Union-Find Optimizations:
   - Path compression in Find operation
   - Union by size vs Union by rank
   - Time complexity analysis with these optimizations

2. Applications:
   - Connected components in graphs
   - Social network friend groups
   - Grid-based problems (islands)
   - Redundant connections detection
   - Dynamic connectivity

3. Implementation Details:
   - Recursive vs iterative Find implementation
   - Proper size tracking during unions
   - Handling of disjoint sets in various problem domains

4. Performance Considerations:
   - Theoretical comparison of Union by Size vs Union by Rank
   - Impact of path compression
   - Analysis of inverse Ackermann function
   - Practical performance in different scenarios

5. Union by Size vs Union by Rank:
   - Union by Size is sometimes more intuitive (tracking actual set sizes)
   - Union by Rank provides the same asymptotic guarantees
   - Union by Size might be more efficient for certain applications
   - Both provide O(α(n)) amortized time complexity

COMMON MISTAKES TO AVOID:
1. Not implementing path compression in Find operation
2. Incorrectly updating sizes during Union
3. Not checking if elements are already in the same set before union
4. Forgetting to update the size after merging sets
5. Using the wrong representative in the Union operation

RELATED PROBLEMS:
1. Number of Connected Components in an Undirected Graph (LeetCode 323)
2. Redundant Connection (LeetCode 684)
3. Accounts Merge (LeetCode 721)
4. Most Stones Removed with Same Row or Column (LeetCode 947)
5. Satisfiability of Equality Equations (LeetCode 990)
*/
