/*
PROBLEM: Articulation Point
DIFFICULTY: Hard
COMPANIES: Amazon, Google, Microsoft, Facebook
RELATED TO: https://www.geeksforgeeks.org/articulation-points-or-cut-vertices-in-a-graph/

PROBLEM STATEMENT:
An articulation point (or cut vertex) in an undirected connected graph is a vertex whose removal (along with all its adjacent edges) disconnects the graph into two or more components.

Given an undirected connected graph with n nodes labeled from 0 to n-1, find all articulation points in the graph.

Example:
Input: n = 5, edges = [[0,1],[0,2],[1,2],[0,3],[3,4]]
Output: [0,3]
Explanation: 
- Removing vertex 0 disconnects the graph into components [1,2] and [3,4].
- Removing vertex 3 disconnects the graph into components [0,1,2] and [4].

APPROACH & INTUITION:
We can use Tarjan's algorithm to find articulation points in a graph, similar to finding bridges. The key ideas are:

1. DFS traversal: Perform a depth-first search traversal of the graph.
2. Discovery time: For each vertex, keep track of the time when it was discovered during DFS.
3. Low time: For each vertex, keep track of the lowest discovery time reachable from the vertex.
4. Articulation point conditions:
   a. Root of DFS tree: If the root has more than one child in the DFS tree.
   b. Non-root vertex: If a vertex u has a child v such that no vertex in the subtree rooted at v has a back edge to an ancestor of u (low[v] >= disc[u]).

The algorithm works as follows:
1. Start DFS from any vertex.
2. For each vertex, set discovery time and low time initially to the current time.
3. Increment time and recursively visit all unvisited neighbors.
4. For each neighbor v of u:
   a. If v is not visited, recursively visit v and update low[u] = min(low[u], low[v]).
   b. If v is visited but not the parent of u, update low[u] = min(low[u], disc[v]).
5. Check articulation point conditions:
   a. If u is the root of the DFS tree and has more than one child, u is an articulation point.
   b. If u is not the root and for any child v, low[v] >= disc[u], u is an articulation point.

TIME COMPLEXITY:
- Time Complexity: O(V + E) where V is the number of vertices and E is the number of edges
- Space Complexity: O(V) for storing discovery time, low time, and visited status

SDE II INTERVIEW FOCUS:
- Understanding the concept of articulation points (cut vertices)
- Implementing Tarjan's algorithm correctly
- Handling various edge cases (no articulation points, all vertices are articulation points, etc.)
- Analyzing the time and space complexity
*/

#include <bits/stdc++.h>
using namespace std;

class ArticulationPoint {
private:
    // Helper function for Tarjan's algorithm
    static void dfs(int u, int parent, int& time, vector<int>& disc, vector<int>& low, 
                  vector<bool>& visited, vector<bool>& isArticulation, vector<vector<int>>& adj) {
        // Mark the current node as visited
        visited[u] = true;
        
        // Initialize discovery time and low value
        disc[u] = low[u] = ++time;
        
        // Count children in DFS tree
        int children = 0;
        
        // Visit all neighbors
        for (int v : adj[u]) {
            // If v is the parent of u, skip
            if (v == parent) {
                continue;
            }
            
            // If v is not visited yet, make it a child of u in DFS tree
            if (!visited[v]) {
                children++;
                dfs(v, u, time, disc, low, visited, isArticulation, adj);
                
                // Check if the subtree rooted at v has a connection to an ancestor of u
                low[u] = min(low[u], low[v]);
                
                // u is an articulation point in the following cases:
                // (1) u is the root of DFS tree and has more than one child
                if (parent == -1 && children > 1) {
                    isArticulation[u] = true;
                }
                
                // (2) u is not the root and low value of one of its children is >= discovery value of u
                if (parent != -1 && low[v] >= disc[u]) {
                    isArticulation[u] = true;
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
    static vector<int> findArticulationPoints(int n, vector<vector<int>>& edges) {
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
        vector<bool> isArticulation(n, false); // Track articulation points
        
        // Run Tarjan's algorithm for each unvisited vertex
        int time = 0;
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                dfs(i, -1, time, disc, low, visited, isArticulation, adj);
            }
        }
        
        // Collect all articulation points
        vector<int> articulationPoints;
        for (int i = 0; i < n; i++) {
            if (isArticulation[i]) {
                articulationPoints.push_back(i);
            }
        }
        
        return articulationPoints;
    }
    
    // APPROACH 2: Brute Force (remove each vertex and check connectivity)
    static vector<int> findArticulationPointsBruteForce(int n, vector<vector<int>>& edges) {
        vector<int> articulationPoints;
        
        // For each vertex, remove it and check if the graph becomes disconnected
        for (int u = 0; u < n; u++) {
            // Build adjacency list without the current vertex
            vector<vector<int>> adj(n);
            for (const auto& edge : edges) {
                int v1 = edge[0];
                int v2 = edge[1];
                
                // Skip edges connected to the current vertex
                if (v1 == u || v2 == u) {
                    continue;
                }
                
                adj[v1].push_back(v2);
                adj[v2].push_back(v1);
            }
            
            // Check if the graph is still connected
            vector<bool> visited(n, false);
            visited[u] = true; // Mark the removed vertex as visited
            
            // Find a starting vertex for BFS
            int start = -1;
            for (int i = 0; i < n; i++) {
                if (i != u) {
                    start = i;
                    break;
                }
            }
            
            // If all vertices are removed, skip
            if (start == -1) {
                continue;
            }
            
            // BFS to count reachable vertices
            queue<int> q;
            q.push(start);
            visited[start] = true;
            int count = 1; // Count of reachable vertices (excluding the removed vertex)
            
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
            
            // If not all vertices are reachable, the vertex is an articulation point
            if (count < n - 1) {
                articulationPoints.push_back(u);
            }
        }
        
        return articulationPoints;
    }
    
    // VARIATION 1: Count the number of articulation points
    static int countArticulationPoints(int n, vector<vector<int>>& edges) {
        vector<int> articulationPoints = findArticulationPoints(n, edges);
        return articulationPoints.size();
    }
    
    // VARIATION 2: Find components after removing an articulation point
    static vector<vector<int>> findComponentsAfterRemovingArticulationPoint(int n, vector<vector<int>>& edges, int articulationPoint) {
        // Build adjacency list without the articulation point
        vector<vector<int>> adj(n);
        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            
            // Skip edges connected to the articulation point
            if (u == articulationPoint || v == articulationPoint) {
                continue;
            }
            
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        
        // Find connected components using BFS
        vector<bool> visited(n, false);
        visited[articulationPoint] = true; // Mark the articulation point as visited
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
    
    // VARIATION 3: Find the most critical articulation point (the one that creates the most disconnected components)
    static int findMostCriticalArticulationPoint(int n, vector<vector<int>>& edges) {
        vector<int> articulationPoints = findArticulationPoints(n, edges);
        
        // If there are no articulation points, return -1
        if (articulationPoints.empty()) {
            return -1;
        }
        
        int maxComponents = 0;
        int mostCriticalPoint = -1;
        
        for (int point : articulationPoints) {
            vector<vector<int>> components = findComponentsAfterRemovingArticulationPoint(n, edges, point);
            
            if (components.size() > maxComponents) {
                maxComponents = components.size();
                mostCriticalPoint = point;
            }
        }
        
        return mostCriticalPoint;
    }
    
    // VARIATION 4: Check if a graph is biconnected (no articulation points)
    static bool isBiconnected(int n, vector<vector<int>>& edges) {
        // A graph is biconnected if it is connected and has no articulation points
        
        // Check if the graph is connected
        if (edges.empty()) {
            return n <= 1; // An empty graph is biconnected only if it has 0 or 1 vertex
        }
        
        // Build the adjacency list
        vector<vector<int>> adj(n);
        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        
        // Check if the graph is connected
        vector<bool> visited(n, false);
        queue<int> q;
        q.push(0); // Start BFS from vertex 0
        visited[0] = true;
        int count = 1; // Count of reachable vertices
        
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
        
        // If not all vertices are reachable, the graph is not connected
        if (count < n) {
            return false;
        }
        
        // Check if there are any articulation points
        vector<int> articulationPoints = findArticulationPoints(n, edges);
        return articulationPoints.empty();
    }
};

// Test cases
int main() {
    cout << "=== ARTICULATION POINT ===\n\n";
    
    // Test Case 1: Simple graph with articulation points
    cout << "Test Case 1: Simple graph with articulation points\n";
    int n1 = 5;
    vector<vector<int>> edges1 = {{0, 1}, {0, 2}, {1, 2}, {0, 3}, {3, 4}};
    
    cout << "Graph with " << n1 << " vertices and edges: ";
    for (const auto& edge : edges1) {
        cout << "(" << edge[0] << "," << edge[1] << ") ";
    }
    cout << endl;
    
    vector<int> articulationPoints1 = ArticulationPoint::findArticulationPoints(n1, edges1);
    
    cout << "Articulation Points: ";
    for (int point : articulationPoints1) {
        cout << point << " ";
    }
    cout << endl;
    
    // Test Case 2: Graph with no articulation points (cycle)
    cout << "\nTest Case 2: Graph with no articulation points (cycle)\n";
    int n2 = 4;
    vector<vector<int>> edges2 = {{0, 1}, {1, 2}, {2, 3}, {3, 0}};
    
    cout << "Graph with " << n2 << " vertices and edges: ";
    for (const auto& edge : edges2) {
        cout << "(" << edge[0] << "," << edge[1] << ") ";
    }
    cout << endl;
    
    vector<int> articulationPoints2 = ArticulationPoint::findArticulationPoints(n2, edges2);
    
    cout << "Articulation Points: ";
    if (articulationPoints2.empty()) {
        cout << "None";
    } else {
        for (int point : articulationPoints2) {
            cout << point << " ";
        }
    }
    cout << endl;
    
    // Test Case 3: Graph with multiple articulation points
    cout << "\nTest Case 3: Graph with multiple articulation points\n";
    int n3 = 7;
    vector<vector<int>> edges3 = {
        {0, 1}, {1, 2}, {2, 0}, // Triangle 0-1-2
        {2, 3}, // Bridge between two parts
        {3, 4}, {4, 5}, {5, 6}, {6, 3} // Diamond 3-4-5-6
    };
    
    cout << "Graph with " << n3 << " vertices and edges: ";
    for (const auto& edge : edges3) {
        cout << "(" << edge[0] << "," << edge[1] << ") ";
    }
    cout << endl;
    
    vector<int> articulationPoints3 = ArticulationPoint::findArticulationPoints(n3, edges3);
    
    cout << "Articulation Points: ";
    for (int point : articulationPoints3) {
        cout << point << " ";
    }
    cout << endl;
    
    // Test Case 4: Count articulation points
    cout << "\nTest Case 4: Count articulation points\n";
    int n4 = 7;
    vector<vector<int>> edges4 = {
        {0, 1}, {1, 2}, {2, 0}, // Triangle 0-1-2
        {2, 3}, // Bridge between two parts
        {3, 4}, {4, 5}, {5, 6}, {6, 3} // Diamond 3-4-5-6
    };
    
    int count4 = ArticulationPoint::countArticulationPoints(n4, edges4);
    cout << "Number of articulation points: " << count4 << endl;
    
    // Test Case 5: Find components after removing an articulation point
    cout << "\nTest Case 5: Find components after removing an articulation point\n";
    int n5 = 5;
    vector<vector<int>> edges5 = {{0, 1}, {0, 2}, {1, 2}, {0, 3}, {3, 4}};
    int articulationPoint5 = 0; // We know 0 is an articulation point
    
    vector<vector<int>> components5 = ArticulationPoint::findComponentsAfterRemovingArticulationPoint(n5, edges5, articulationPoint5);
    
    cout << "Components after removing articulation point " << articulationPoint5 << ":" << endl;
    for (int i = 0; i < components5.size(); i++) {
        cout << "Component " << i + 1 << ": ";
        for (int vertex : components5[i]) {
            cout << vertex << " ";
        }
        cout << endl;
    }
    
    // Test Case 6: Find the most critical articulation point
    cout << "\nTest Case 6: Find the most critical articulation point\n";
    int n6 = 8;
    vector<vector<int>> edges6 = {
        {0, 1}, {1, 2}, {2, 0}, // Triangle 0-1-2
        {2, 3}, // Bridge between parts
        {3, 4}, {3, 5}, {3, 6}, {3, 7} // Star from 3
    };
    
    cout << "Graph with " << n6 << " vertices and edges: ";
    for (const auto& edge : edges6) {
        cout << "(" << edge[0] << "," << edge[1] << ") ";
    }
    cout << endl;
    
    int criticalPoint6 = ArticulationPoint::findMostCriticalArticulationPoint(n6, edges6);
    cout << "Most critical articulation point: " << criticalPoint6 << endl;
    
    // Test Case 7: Check if a graph is biconnected
    cout << "\nTest Case 7: Check if a graph is biconnected\n";
    int n7_1 = 4;
    vector<vector<int>> edges7_1 = {{0, 1}, {1, 2}, {2, 3}, {3, 0}}; // Cycle
    
    bool isBiconnected7_1 = ArticulationPoint::isBiconnected(n7_1, edges7_1);
    cout << "Is graph 1 biconnected? " << (isBiconnected7_1 ? "Yes" : "No") << endl;
    
    int n7_2 = 5;
    vector<vector<int>> edges7_2 = {{0, 1}, {0, 2}, {1, 2}, {0, 3}, {3, 4}}; // Has articulation points
    
    bool isBiconnected7_2 = ArticulationPoint::isBiconnected(n7_2, edges7_2);
    cout << "Is graph 2 biconnected? " << (isBiconnected7_2 ? "Yes" : "No") << endl;
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Articulation Points in Graph:
   - An articulation point is a vertex whose removal increases the number of connected components
   - In real-world networks, articulation points represent critical nodes or single points of failure
   - Used in network reliability analysis, vulnerability assessment, and fault tolerance planning

2. Tarjan's Algorithm:
   - Uses DFS to find articulation points in O(V+E) time
   - Efficient single-pass algorithm compared to the naive O(V*(V+E)) approach
   - Uses discovery time and low time concepts to identify articulation points

3. Applications:
   - Network Design: Identifying critical nodes in computer networks
   - Infrastructure Planning: Finding vulnerabilities in road networks, power grids, etc.
   - Social Network Analysis: Identifying key individuals connecting different communities
   - Security: Identifying potential points of attack in a system

4. Edge Cases and Optimizations:
   - Handling disconnected graphs
   - Special consideration for the root of the DFS tree
   - Dealing with parallel edges and self-loops
   - Early termination optimizations when only checking for existence

5. Extensions:
   - Finding bridges (edges whose removal disconnects the graph)
   - Computing biconnected components (maximal biconnected subgraphs)
   - Finding the minimum number of vertices to add to make a graph biconnected

COMMON MISTAKES TO AVOID:
1. Not handling the root of the DFS tree differently from other vertices
2. Confusing articulation points (vertices) with bridges (edges)
3. Incorrectly updating low values during DFS traversal
4. Not handling disconnected graphs properly
5. Misunderstanding the articulation point condition (low[v] >= disc[u] for non-root)

RELATED PROBLEMS:
1. Critical Connections in a Network (Bridges in Graph)
2. Biconnected Components
3. Strongly Connected Components
4. Minimum Spanning Tree with Constraints
5. Network Flow and Cut Vertices
*/
