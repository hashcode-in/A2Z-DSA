/*
PROBLEM: Bridges in Graph
DIFFICULTY: Hard
COMPANIES: Amazon, Google, Microsoft, Facebook
LEETCODE: https://leetcode.com/problems/critical-connections-in-a-network/

PROBLEM STATEMENT:
A critical edge (or bridge) in an undirected connected graph is an edge whose removal disconnects the graph into two or more components.

Given an undirected connected graph with n nodes labeled from 0 to n-1 and a list of edges, find all critical edges (bridges) in the graph.

Example:
Input: n = 4, edges = [[0,1],[1,2],[2,0],[1,3]]
Output: [[1,3]]
Explanation: The edge [1,3] is a bridge, removing it disconnects the graph into two components: [0,1,2] and [3].

APPROACH & INTUITION:
We can use Tarjan's algorithm to find bridges in a graph. The key ideas are:

1. DFS traversal: Perform a depth-first search traversal of the graph.
2. Discovery time: For each vertex, keep track of the time when it was discovered during DFS.
3. Low time: For each vertex, keep track of the lowest discovery time reachable from the vertex.
4. Bridge condition: An edge (u, v) is a bridge if low[v] > disc[u], meaning there's no back edge from v or its descendants to u or u's ancestors.

The algorithm works as follows:
1. Start DFS from any vertex.
2. For each vertex, set discovery time and low time initially to the current time.
3. Increment time and recursively visit all unvisited neighbors.
4. For each neighbor v of u:
   a. If v is not visited, recursively visit v and update low[u] = min(low[u], low[v]).
   b. If v is visited but not the parent of u, update low[u] = min(low[u], disc[v]).
5. After processing a vertex u, if for any of its child v, low[v] > disc[u], then (u, v) is a bridge.

TIME COMPLEXITY:
- Time Complexity: O(V + E) where V is the number of vertices and E is the number of edges
- Space Complexity: O(V) for storing discovery time, low time, and visited status

SDE II INTERVIEW FOCUS:
- Understanding the concept of bridges and articulation points
- Implementing Tarjan's algorithm correctly
- Handling various edge cases (no bridges, all edges are bridges, cycles, etc.)
- Analyzing the time and space complexity
*/

#include <bits/stdc++.h>
using namespace std;

class BridgesInGraph {
private:
    // Helper function for Tarjan's algorithm
    static void dfs(int u, int parent, int& time, vector<int>& disc, vector<int>& low, 
                  vector<bool>& visited, vector<vector<int>>& adj, vector<vector<int>>& bridges) {
        // Mark the current node as visited
        visited[u] = true;
        
        // Initialize discovery time and low value
        disc[u] = low[u] = ++time;
        
        // Visit all neighbors
        for (int v : adj[u]) {
            // If v is the parent of u, skip
            if (v == parent) {
                continue;
            }
            
            // If v is not visited yet, make it a child of u in DFS tree
            if (!visited[v]) {
                dfs(v, u, time, disc, low, visited, adj, bridges);
                
                // Check if the subtree rooted at v has a connection to an ancestor of u
                low[u] = min(low[u], low[v]);
                
                // If the lowest vertex reachable from subtree under v is below u in DFS tree, then u-v is a bridge
                if (low[v] > disc[u]) {
                    bridges.push_back({u, v});
                }
            } 
            // Update low value of u for parent function calls
            else {
                low[u] = min(low[u], disc[v]);
            }
        }
    }
    
public:
    // APPROACH 1: Tarjan's Algorithm
    static vector<vector<int>> findBridges(int n, vector<vector<int>>& edges) {
        // Build the adjacency list
        vector<vector<int>> adj(n);
        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        
        // Initialize variables for Tarjan's algorithm
        vector<int> disc(n, -1); // Discovery time of each vertex
        vector<int> low(n, -1);  // Earliest visited vertex reachable from subtree rooted at vertex
        vector<bool> visited(n, false); // Track visited vertices
        vector<vector<int>> bridges; // Store the bridges
        
        // Run Tarjan's algorithm for each unvisited vertex
        int time = 0;
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                dfs(i, -1, time, disc, low, visited, adj, bridges);
            }
        }
        
        return bridges;
    }
    
    // APPROACH 2: Brute Force (remove each edge and check connectivity)
    static vector<vector<int>> findBridgesBruteForce(int n, vector<vector<int>>& edges) {
        vector<vector<int>> bridges;
        
        // For each edge, remove it and check if the graph becomes disconnected
        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            
            // Build adjacency list without the current edge
            vector<vector<int>> adj(n);
            for (const auto& e : edges) {
                if ((e[0] == u && e[1] == v) || (e[0] == v && e[1] == u)) {
                    continue; // Skip the current edge
                }
                adj[e[0]].push_back(e[1]);
                adj[e[1]].push_back(e[0]);
            }
            
            // Check if the graph is still connected
            vector<bool> visited(n, false);
            int count = 0; // Count of reachable vertices
            
            // BFS starting from vertex 0
            queue<int> q;
            q.push(0);
            visited[0] = true;
            count = 1;
            
            while (!q.empty()) {
                int curr = q.front();
                q.pop();
                
                for (int neighbor : adj[curr]) {
                    if (!visited[neighbor]) {
                        visited[neighbor] = true;
                        q.push(neighbor);
                        count++;
                    }
                }
            }
            
            // If not all vertices are reachable, the edge is a bridge
            if (count < n) {
                bridges.push_back({u, v});
            }
        }
        
        return bridges;
    }
    
    // VARIATION 1: Count the number of bridges
    static int countBridges(int n, vector<vector<int>>& edges) {
        vector<vector<int>> bridges = findBridges(n, edges);
        return bridges.size();
    }
    
    // VARIATION 2: Find components after removing all bridges
    static vector<vector<int>> findComponentsAfterRemovingBridges(int n, vector<vector<int>>& edges) {
        // Find all bridges
        vector<vector<int>> bridges = findBridges(n, edges);
        
        // Build adjacency list without bridges
        vector<vector<int>> adj(n);
        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            
            // Check if this edge is a bridge
            bool isBridge = false;
            for (const auto& bridge : bridges) {
                if ((bridge[0] == u && bridge[1] == v) || (bridge[0] == v && bridge[1] == u)) {
                    isBridge = true;
                    break;
                }
            }
            
            // If not a bridge, add to adjacency list
            if (!isBridge) {
                adj[u].push_back(v);
                adj[v].push_back(u);
            }
        }
        
        // Find connected components using BFS
        vector<bool> visited(n, false);
        vector<vector<int>> components;
        
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                vector<int> component;
                queue<int> q;
                q.push(i);
                visited[i] = true;
                
                while (!q.empty()) {
                    int curr = q.front();
                    q.pop();
                    component.push_back(curr);
                    
                    for (int neighbor : adj[curr]) {
                        if (!visited[neighbor]) {
                            visited[neighbor] = true;
                            q.push(neighbor);
                        }
                    }
                }
                
                components.push_back(component);
            }
        }
        
        return components;
    }
    
    // VARIATION 3: Check if a graph can be made 2-edge-connected by adding one edge
    static bool canMake2EdgeConnected(int n, vector<vector<int>>& edges) {
        // Find all bridges
        vector<vector<int>> bridges = findBridges(n, edges);
        
        // If there are no bridges, the graph is already 2-edge-connected
        if (bridges.empty()) {
            return true;
        }
        
        // If there is only one bridge, we can add an edge to make the graph 2-edge-connected
        if (bridges.size() == 1) {
            return true;
        }
        
        // Find connected components after removing all bridges
        vector<vector<int>> components = findComponentsAfterRemovingBridges(n, edges);
        
        // If there are only 2 components, we can add an edge between them to make the graph 2-edge-connected
        return components.size() == 2;
    }
};

// Test cases
int main() {
    cout << "=== BRIDGES IN GRAPH ===\n\n";
    
    // Test Case 1: Graph with one bridge
    cout << "Test Case 1: Graph with one bridge\n";
    int n1 = 4;
    vector<vector<int>> edges1 = {{0, 1}, {1, 2}, {2, 0}, {1, 3}};
    
    cout << "Graph with " << n1 << " vertices and edges: ";
    for (const auto& edge : edges1) {
        cout << "(" << edge[0] << "," << edge[1] << ") ";
    }
    cout << endl;
    
    vector<vector<int>> bridges1 = BridgesInGraph::findBridges(n1, edges1);
    
    cout << "Bridges: ";
    for (const auto& bridge : bridges1) {
        cout << "(" << bridge[0] << "," << bridge[1] << ") ";
    }
    cout << endl;
    
    // Test Case 2: Graph with multiple bridges
    cout << "\nTest Case 2: Graph with multiple bridges\n";
    int n2 = 7;
    vector<vector<int>> edges2 = {
        {0, 1}, {1, 2}, {2, 0}, // Triangle 0-1-2
        {2, 3}, {3, 4}, // Bridge 2-3 and 3-4
        {4, 5}, {5, 6}, {6, 4}  // Triangle 4-5-6
    };
    
    cout << "Graph with " << n2 << " vertices and edges: ";
    for (const auto& edge : edges2) {
        cout << "(" << edge[0] << "," << edge[1] << ") ";
    }
    cout << endl;
    
    vector<vector<int>> bridges2 = BridgesInGraph::findBridges(n2, edges2);
    
    cout << "Bridges: ";
    for (const auto& bridge : bridges2) {
        cout << "(" << bridge[0] << "," << bridge[1] << ") ";
    }
    cout << endl;
    
    // Test Case 3: Graph with no bridges (complete graph)
    cout << "\nTest Case 3: Graph with no bridges (complete graph)\n";
    int n3 = 4;
    vector<vector<int>> edges3 = {
        {0, 1}, {0, 2}, {0, 3},
        {1, 2}, {1, 3},
        {2, 3}
    };
    
    cout << "Graph with " << n3 << " vertices and edges: ";
    for (const auto& edge : edges3) {
        cout << "(" << edge[0] << "," << edge[1] << ") ";
    }
    cout << endl;
    
    vector<vector<int>> bridges3 = BridgesInGraph::findBridges(n3, edges3);
    
    cout << "Bridges: ";
    if (bridges3.empty()) {
        cout << "None";
    } else {
        for (const auto& bridge : bridges3) {
            cout << "(" << bridge[0] << "," << bridge[1] << ") ";
        }
    }
    cout << endl;
    
    // Test Case 4: Count bridges
    cout << "\nTest Case 4: Count bridges\n";
    int n4 = 7;
    vector<vector<int>> edges4 = {
        {0, 1}, {1, 2}, {2, 0}, // Triangle 0-1-2
        {2, 3}, {3, 4}, // Bridge 2-3 and 3-4
        {4, 5}, {5, 6}, {6, 4}  // Triangle 4-5-6
    };
    
    int count4 = BridgesInGraph::countBridges(n4, edges4);
    cout << "Number of bridges: " << count4 << endl;
    
    // Test Case 5: Find components after removing bridges
    cout << "\nTest Case 5: Find components after removing bridges\n";
    int n5 = 7;
    vector<vector<int>> edges5 = {
        {0, 1}, {1, 2}, {2, 0}, // Triangle 0-1-2
        {2, 3}, {3, 4}, // Bridge 2-3 and 3-4
        {4, 5}, {5, 6}, {6, 4}  // Triangle 4-5-6
    };
    
    vector<vector<int>> components5 = BridgesInGraph::findComponentsAfterRemovingBridges(n5, edges5);
    
    cout << "Components after removing bridges: " << endl;
    for (int i = 0; i < components5.size(); i++) {
        cout << "Component " << i + 1 << ": ";
        for (int vertex : components5[i]) {
            cout << vertex << " ";
        }
        cout << endl;
    }
    
    // Test Case 6: Check if graph can be made 2-edge-connected
    cout << "\nTest Case 6: Check if graph can be made 2-edge-connected\n";
    int n6_1 = 4;
    vector<vector<int>> edges6_1 = {{0, 1}, {1, 2}, {2, 0}, {1, 3}};
    
    bool can6_1 = BridgesInGraph::canMake2EdgeConnected(n6_1, edges6_1);
    cout << "Can make 2-edge-connected (Graph 1): " << (can6_1 ? "Yes" : "No") << endl;
    
    int n6_2 = 7;
    vector<vector<int>> edges6_2 = {
        {0, 1}, {1, 2}, {2, 0}, // Triangle 0-1-2
        {2, 3}, {3, 4}, // Bridge 2-3 and 3-4
        {4, 5}, {5, 6}, {6, 4}  // Triangle 4-5-6
    };
    
    bool can6_2 = BridgesInGraph::canMake2EdgeConnected(n6_2, edges6_2);
    cout << "Can make 2-edge-connected (Graph 2): " << (can6_2 ? "Yes" : "No") << endl;
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Bridges in Graph:
   - A bridge is an edge whose removal increases the number of connected components
   - In real-world networks, bridges represent critical connections or single points of failure
   - Used in network reliability analysis, vulnerability assessment, and fault tolerance planning

2. Tarjan's Algorithm:
   - Uses DFS to find bridges in O(V+E) time
   - Efficient single-pass algorithm compared to the naive O(E*(V+E)) approach
   - Uses discovery time and low time concepts to identify bridges

3. Applications:
   - Network Design: Identifying critical links in computer networks
   - Infrastructure Planning: Finding vulnerabilities in road networks, power grids, etc.
   - Social Network Analysis: Identifying bridges between communities

4. Edge Cases and Optimizations:
   - Handling disconnected graphs
   - Dealing with parallel edges and self-loops
   - Early termination optimizations when only checking for the existence of bridges

5. Extensions:
   - Finding articulation points (vertices whose removal disconnects the graph)
   - Computing biconnected components (maximal biconnected subgraphs)
   - Making a graph 2-edge-connected by adding minimal edges

COMMON MISTAKES TO AVOID:
1. Not handling parent vertices correctly in DFS, leading to false bridge detection
2. Confusing articulation points (vertices) with bridges (edges)
3. Incorrectly updating low values during DFS traversal
4. Not handling disconnected graphs properly
5. Misunderstanding the bridge condition (low[v] > disc[u] vs. low[v] >= disc[u])

RELATED PROBLEMS:
1. Critical Connections in a Network (LeetCode)
2. Articulation Points / Cut Vertices
3. Biconnected Components
4. Strongly Connected Components
5. Minimum Spanning Tree with Constraints
*/
