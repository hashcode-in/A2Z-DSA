/*
PROBLEM: Bipartite Graph
DIFFICULTY: Medium
COMPANIES: Amazon, Google, Microsoft, Facebook, Apple
LEETCODE: https://leetcode.com/problems/is-graph-bipartite/

PROBLEM STATEMENT:
There is an undirected graph with n nodes, where each node is numbered between 0 and n - 1. You are given a 2D array graph, 
where graph[u] is an array of nodes that node u is adjacent to. More formally, for each v in graph[u], there is an 
undirected edge between node u and node v.

The graph has the following properties:
- There are no self-edges (graph[u] does not contain u).
- There are no parallel edges (graph[u] does not contain duplicate values).
- If v is in graph[u], then u is in graph[v] (the graph is undirected).
- The graph may not be connected, meaning there may be two nodes u and v such that there is no path between them.

A graph is bipartite if the nodes can be partitioned into two independent sets A and B such that every edge in the 
graph connects a node in set A and a node in set B.

Return true if and only if it is bipartite.

Example 1:
Input: graph = [[1,3],[0,2],[1,3],[0,2]]
Output: true
Explanation: The graph can be partitioned into two sets: {0, 2} and {1, 3}.

Example 2:
Input: graph = [[1,2,3],[0,2],[0,1,3],[0,2]]
Output: false
Explanation: The graph cannot be partitioned into two sets such that every edge connects a node from one set to a node from the other set.

APPROACH & INTUITION:
The problem is equivalent to determining if the graph can be colored using 2 colors such that no adjacent nodes have the same color.
We can solve this using either BFS or DFS:

1. Start with any node and color it (e.g., color 0).
2. Color all its neighbors with the opposite color (e.g., color 1).
3. Continue BFS/DFS, ensuring that each node's neighbors have the opposite color.
4. If at any point, we find an adjacent node with the same color, the graph is not bipartite.

TIME COMPLEXITY: O(V + E) where V is the number of vertices and E is the number of edges
SPACE COMPLEXITY: O(V) for the color array and recursion/queue stack

SDE II INTERVIEW FOCUS:
- Graph coloring problem understanding
- BFS vs DFS approach
- Handling disconnected components
- Edge cases like empty graph or a single node

VARIATIONS:
1. Find the maximum number of edges that can be added while keeping the graph bipartite
2. Determine if a graph is k-partite (a generalization of bipartite to k sets)
3. Find the minimum number of edges to remove to make a graph bipartite
*/

#include <bits/stdc++.h>
using namespace std;

class BipartiteGraph {
public:
    // APPROACH 1: DFS for checking if a graph is bipartite
    static bool isBipartiteDFS(vector<vector<int>>& graph) {
        int n = graph.size();
        
        // Color array: -1 for uncolored, 0 for first color, 1 for second color
        vector<int> color(n, -1);
        
        // Check each component (in case the graph is not connected)
        for (int i = 0; i < n; i++) {
            if (color[i] == -1) {
                // Start coloring with color 0
                if (!dfsColor(graph, i, 0, color)) {
                    return false; // Not bipartite
                }
            }
        }
        
        return true; // The graph is bipartite
    }
    
private:
    // DFS helper to color the graph
    static bool dfsColor(vector<vector<int>>& graph, int node, int nodeColor, vector<int>& color) {
        color[node] = nodeColor; // Color the current node
        
        // Check all adjacent nodes
        for (int neighbor : graph[node]) {
            // If uncolored, color it with the opposite color
            if (color[neighbor] == -1) {
                if (!dfsColor(graph, neighbor, 1 - nodeColor, color)) {
                    return false; // Propagate failure
                }
            } 
            // If already colored and has the same color as the current node
            else if (color[neighbor] == nodeColor) {
                return false; // Not bipartite
            }
        }
        
        return true; // This component is bipartite so far
    }
    
public:
    // APPROACH 2: BFS for checking if a graph is bipartite
    static bool isBipartiteBFS(vector<vector<int>>& graph) {
        int n = graph.size();
        
        // Color array: -1 for uncolored, 0 for first color, 1 for second color
        vector<int> color(n, -1);
        
        // Check each component (in case the graph is not connected)
        for (int i = 0; i < n; i++) {
            if (color[i] == -1) {
                // Start BFS from node i
                queue<int> q;
                q.push(i);
                color[i] = 0; // Color the starting node
                
                while (!q.empty()) {
                    int node = q.front();
                    q.pop();
                    
                    // Check all neighbors
                    for (int neighbor : graph[node]) {
                        // If uncolored, color it with the opposite color
                        if (color[neighbor] == -1) {
                            color[neighbor] = 1 - color[node];
                            q.push(neighbor);
                        } 
                        // If already colored and has the same color as the current node
                        else if (color[neighbor] == color[node]) {
                            return false; // Not bipartite
                        }
                    }
                }
            }
        }
        
        return true; // The graph is bipartite
    }
    
    // APPROACH 3: Union-Find for bipartite checking (alternative approach)
    static bool isBipartiteUnionFind(vector<vector<int>>& graph) {
        int n = graph.size();
        
        // Initialize Union-Find data structure
        vector<int> parent(n), rank(n, 0);
        for (int i = 0; i < n; i++) {
            parent[i] = i; // Each node is its own parent initially
        }
        
        // Find function with path compression
        function<int(int)> find = [&](int x) -> int {
            if (parent[x] != x) {
                parent[x] = find(parent[x]); // Path compression
            }
            return parent[x];
        };
        
        // Union function
        auto unite = [&](int x, int y) {
            int rootX = find(x);
            int rootY = find(y);
            
            if (rootX == rootY) return;
            
            // Union by rank
            if (rank[rootX] < rank[rootY]) {
                parent[rootX] = rootY;
            } else if (rank[rootX] > rank[rootY]) {
                parent[rootY] = rootX;
            } else {
                parent[rootY] = rootX;
                rank[rootX]++;
            }
        };
        
        // For each node, union all its non-adjacent nodes
        for (int i = 0; i < n; i++) {
            // Create sets of non-adjacent nodes
            for (int j = 0; j < n; j++) {
                if (i != j && find(i) != find(j) && 
                    std::find(graph[i].begin(), graph[i].end(), j) == graph[i].end()) {
                    unite(i, j);
                }
            }
            
            // Check if any adjacent nodes are in the same set
            for (int adj : graph[i]) {
                if (find(i) == find(adj)) {
                    return false; // Not bipartite
                }
            }
        }
        
        return true; // The graph is bipartite
    }
    
    // VARIATION 1: Maximum edges that can be added while keeping the graph bipartite
    static int maxEdgesAddBipartite(vector<vector<int>>& graph) {
        int n = graph.size();
        
        // Check if the graph is bipartite first
        if (!isBipartiteBFS(graph)) {
            return 0; // Cannot add any more edges
        }
        
        // Color the graph
        vector<int> color(n, -1);
        
        for (int i = 0; i < n; i++) {
            if (color[i] == -1) {
                // Start BFS from node i
                queue<int> q;
                q.push(i);
                color[i] = 0;
                
                while (!q.empty()) {
                    int node = q.front();
                    q.pop();
                    
                    for (int neighbor : graph[node]) {
                        if (color[neighbor] == -1) {
                            color[neighbor] = 1 - color[node];
                            q.push(neighbor);
                        }
                    }
                }
            }
        }
        
        // Count nodes in each set
        int count0 = 0, count1 = 0;
        for (int c : color) {
            if (c == 0) count0++;
            else if (c == 1) count1++;
        }
        
        // Calculate current number of edges
        int currentEdges = 0;
        for (const auto& neighbors : graph) {
            currentEdges += neighbors.size();
        }
        currentEdges /= 2; // Each edge is counted twice in an undirected graph
        
        // Maximum possible edges between the two sets: count0 * count1
        int maxPossibleEdges = count0 * count1;
        
        // Maximum edges that can be added: max possible - current edges
        return maxPossibleEdges - currentEdges;
    }
    
    // VARIATION 2: Check if a graph is k-partite
    static bool isKPartite(vector<vector<int>>& graph, int k) {
        int n = graph.size();
        
        // Color array: -1 for uncolored, 0 to k-1 for different colors
        vector<int> color(n, -1);
        
        // Check each component
        for (int i = 0; i < n; i++) {
            if (color[i] == -1) {
                if (!bfsColorK(graph, i, k, color)) {
                    return false; // Not k-partite
                }
            }
        }
        
        return true; // The graph is k-partite
    }
    
private:
    // BFS helper to color the graph with k colors
    static bool bfsColorK(vector<vector<int>>& graph, int start, int k, vector<int>& color) {
        queue<int> q;
        q.push(start);
        color[start] = 0; // Start with color 0
        
        while (!q.empty()) {
            int node = q.front();
            q.pop();
            
            // Check all neighbors
            for (int neighbor : graph[node]) {
                if (color[neighbor] == -1) {
                    // Try to assign a different color
                    bool colorAssigned = false;
                    
                    for (int c = 0; c < k; c++) {
                        if (c != color[node]) {
                            // Check if any adjacent node has this color
                            bool canUseColor = true;
                            
                            for (int adj : graph[neighbor]) {
                                if (color[adj] == c) {
                                    canUseColor = false;
                                    break;
                                }
                            }
                            
                            if (canUseColor) {
                                color[neighbor] = c;
                                colorAssigned = true;
                                q.push(neighbor);
                                break;
                            }
                        }
                    }
                    
                    if (!colorAssigned) {
                        return false; // Cannot assign a valid color
                    }
                } 
                // If already colored and has the same color as the current node
                else if (color[neighbor] == color[node]) {
                    return false; // Not k-partite
                }
            }
        }
        
        return true; // This component is k-partite
    }
    
public:
    // VARIATION 3: Minimum edges to remove to make a graph bipartite
    static int minEdgesRemoveBipartite(vector<vector<int>>& graph) {
        int n = graph.size();
        
        // If the graph is already bipartite, no edges need to be removed
        if (isBipartiteBFS(graph)) {
            return 0;
        }
        
        // For simplicity, we'll use a greedy approach
        // Color the graph as much as possible and count conflicting edges
        vector<int> color(n, -1);
        int edgesToRemove = 0;
        
        for (int i = 0; i < n; i++) {
            if (color[i] == -1) {
                // Start BFS from node i
                queue<int> q;
                q.push(i);
                color[i] = 0;
                
                while (!q.empty()) {
                    int node = q.front();
                    q.pop();
                    
                    for (int neighbor : graph[node]) {
                        if (color[neighbor] == -1) {
                            color[neighbor] = 1 - color[node];
                            q.push(neighbor);
                        } else if (color[neighbor] == color[node]) {
                            // Conflicting edge found
                            edgesToRemove++;
                        }
                    }
                }
            }
        }
        
        // Each edge is counted twice in an undirected graph
        return edgesToRemove / 2;
    }
};

// Test utilities
class TestUtils {
public:
    static void printGraph(vector<vector<int>>& graph) {
        cout << "Graph Adjacency List:\n";
        for (int i = 0; i < graph.size(); i++) {
            cout << i << " -> ";
            for (int neighbor : graph[i]) {
                cout << neighbor << " ";
            }
            cout << "\n";
        }
    }
    
    static void printColors(vector<int>& color) {
        cout << "Node Colors: ";
        for (int i = 0; i < color.size(); i++) {
            cout << i << ":" << color[i] << " ";
        }
        cout << "\n";
    }
    
    static vector<int> colorGraph(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<int> color(n, -1);
        
        for (int i = 0; i < n; i++) {
            if (color[i] == -1) {
                queue<int> q;
                q.push(i);
                color[i] = 0;
                
                while (!q.empty()) {
                    int node = q.front();
                    q.pop();
                    
                    for (int neighbor : graph[node]) {
                        if (color[neighbor] == -1) {
                            color[neighbor] = 1 - color[node];
                            q.push(neighbor);
                        }
                    }
                }
            }
        }
        
        return color;
    }
};

// Test cases
int main() {
    cout << "=== BIPARTITE GRAPH ===\n\n";
    
    // Test Case 1: Bipartite graph
    cout << "Test Case 1: Bipartite Graph\n";
    vector<vector<int>> graph1 = {{1, 3}, {0, 2}, {1, 3}, {0, 2}};
    
    TestUtils::printGraph(graph1);
    
    cout << "Is Bipartite (DFS): " << (BipartiteGraph::isBipartiteDFS(graph1) ? "Yes" : "No") << "\n";
    cout << "Is Bipartite (BFS): " << (BipartiteGraph::isBipartiteBFS(graph1) ? "Yes" : "No") << "\n\n";
    
    vector<int> color1 = TestUtils::colorGraph(graph1);
    TestUtils::printColors(color1);
    
    // Test Case 2: Non-bipartite graph
    cout << "\nTest Case 2: Non-bipartite Graph\n";
    vector<vector<int>> graph2 = {{1, 2, 3}, {0, 2}, {0, 1, 3}, {0, 2}};
    
    TestUtils::printGraph(graph2);
    
    cout << "Is Bipartite (DFS): " << (BipartiteGraph::isBipartiteDFS(graph2) ? "Yes" : "No") << "\n";
    cout << "Is Bipartite (BFS): " << (BipartiteGraph::isBipartiteBFS(graph2) ? "Yes" : "No") << "\n";
    
    // Test Case 3: Single node (trivially bipartite)
    cout << "\nTest Case 3: Single Node\n";
    vector<vector<int>> graph3 = {{}};
    
    TestUtils::printGraph(graph3);
    
    cout << "Is Bipartite: " << (BipartiteGraph::isBipartiteDFS(graph3) ? "Yes" : "No") << "\n\n";
    
    // Test Case 4: Disconnected components
    cout << "Test Case 4: Disconnected Components\n";
    vector<vector<int>> graph4 = {{1}, {0}, {3}, {2}, {5}, {4}};
    
    TestUtils::printGraph(graph4);
    
    cout << "Is Bipartite: " << (BipartiteGraph::isBipartiteDFS(graph4) ? "Yes" : "No") << "\n\n";
    
    vector<int> color4 = TestUtils::colorGraph(graph4);
    TestUtils::printColors(color4);
    
    // Test Case 5: Bipartite graph (max edges)
    cout << "Test Case 5: Maximum Edges to Add\n";
    vector<vector<int>> graph5 = {{1}, {0, 2}, {1, 3}, {2}};
    
    TestUtils::printGraph(graph5);
    
    cout << "Is Bipartite: " << (BipartiteGraph::isBipartiteDFS(graph5) ? "Yes" : "No") << "\n";
    cout << "Maximum Edges That Can Be Added: " << BipartiteGraph::maxEdgesAddBipartite(graph5) << "\n\n";
    
    // Test Case 6: K-partite
    cout << "Test Case 6: K-partite Graph\n";
    vector<vector<int>> graph6 = {{1, 4}, {0, 2}, {1, 3}, {2, 4}, {0, 3}};
    
    TestUtils::printGraph(graph6);
    
    cout << "Is 2-partite (Bipartite): " << (BipartiteGraph::isKPartite(graph6, 2) ? "Yes" : "No") << "\n";
    cout << "Is 3-partite: " << (BipartiteGraph::isKPartite(graph6, 3) ? "Yes" : "No") << "\n\n";
    
    // Test Case 7: Minimum edges to remove
    cout << "Test Case 7: Minimum Edges to Remove\n";
    vector<vector<int>> graph7 = {{1, 2, 3}, {0, 2}, {0, 1, 3}, {0, 2}};
    
    TestUtils::printGraph(graph7);
    
    cout << "Is Bipartite: " << (BipartiteGraph::isBipartiteDFS(graph7) ? "Yes" : "No") << "\n";
    cout << "Minimum Edges to Remove: " << BipartiteGraph::minEdgesRemoveBipartite(graph7) << "\n";
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Graph Coloring Problem:
   - The problem of determining if a graph is bipartite is equivalent to determining if it's 2-colorable
   - This is a special case of the graph coloring problem, which is NP-complete for k ≥ 3 colors

2. BFS vs DFS for Bipartite Checking:
   - Both BFS and DFS can be used with similar time and space complexity
   - BFS is often preferred for finding the shortest path (not relevant here)
   - DFS can be more intuitive for recursive implementations

3. Handling Disconnected Components:
   - It's important to check each component of the graph
   - A graph is bipartite only if all of its components are bipartite

4. Time and Space Complexity:
   - Time: O(V + E) for both BFS and DFS approaches
   - Space: O(V) for the color array and recursion/queue stack

5. Applications of Bipartite Graphs:
   - Matching problems (e.g., job assignments)
   - Scheduling problems (e.g., class scheduling)
   - Network flow problems

COMMON MISTAKES TO AVOID:
1. Not handling disconnected components
2. Incorrectly assigning colors (ensure adjacent nodes have different colors)
3. Not checking if the graph is already colored before assigning a color
4. Forgetting to initialize the color array
5. Returning false too early before checking all components

RELATED PROBLEMS:
1. Graph Coloring
2. Maximum Bipartite Matching
3. Minimum Vertex Cover
4. Maximum Cut
5. Odd Cycle Transversal

REAL-WORLD APPLICATIONS:
1. Assignment Problems: Matching workers to jobs, students to dormitories, etc.
2. Scheduling: Creating conflict-free schedules for exams, meetings, etc.
3. Network Design: Organizing nodes in communication networks
4. Chemical Analysis: Modeling molecule structures
5. Social Networks: Analyzing relationships between groups
*/
