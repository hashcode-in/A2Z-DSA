/*
PROBLEM: Kahn's Algorithm for Topological Sorting
DIFFICULTY: Hard
COMPANIES: Amazon, Google, Microsoft, Facebook, LinkedIn
LEETCODE: https://leetcode.com/problems/course-schedule-ii/ (similar concept)

PROBLEM STATEMENT:
Kahn's algorithm is a specific method for performing topological sorting on a directed acyclic graph (DAG).
The algorithm finds a linear ordering of vertices such that for every directed edge (u, v),
vertex u comes before vertex v in the ordering.

Unlike the DFS-based approach, Kahn's algorithm uses BFS and in-degree calculations to find the topological sort.

Example:
Input: Adjacency List of a DAG
[[1, 2], [3], [3], []]
(0 -> 1, 0 -> 2, 1 -> 3, 2 -> 3)

Output: [0, 1, 2, 3] or [0, 2, 1, 3]
Both are valid topological sorts as they maintain the ordering constraint.

APPROACH & INTUITION:
Kahn's Algorithm works as follows:
1. Calculate in-degree (number of incoming edges) for each vertex
2. Identify vertices with in-degree 0 (no dependencies) and add them to a queue
3. While the queue is not empty:
   a. Dequeue a vertex and add it to the result
   b. For each of its neighbors, decrease their in-degree by 1
   c. If a neighbor's in-degree becomes 0, enqueue it
4. If the result contains all vertices, return it; otherwise, the graph has a cycle

TIME COMPLEXITY: O(V + E) where V is the number of vertices and E is the number of edges
SPACE COMPLEXITY: O(V) for the queue and in-degree array

SDE II INTERVIEW FOCUS:
- Understanding the difference between Kahn's algorithm and DFS-based topological sort
- Using Kahn's algorithm for cycle detection
- Applications in dependency resolution and scheduling
- Optimizations and variations of the algorithm

VARIATIONS:
1. Using a priority queue to get lexicographically smallest topological sort
2. Finding the minimum number of elements to remove to make the graph acyclic
3. Determining the longest path in a DAG
*/

#include <bits/stdc++.h>
using namespace std;

class KahnsAlgorithm {
public:
    // APPROACH 1: Basic Kahn's Algorithm for topological sort
    static vector<int> topologicalSort(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<int> inDegree(n, 0);
        
        // Calculate in-degree for each vertex
        for (int u = 0; u < n; u++) {
            for (int v : adj[u]) {
                inDegree[v]++;
            }
        }
        
        // Queue to store vertices with 0 in-degree
        queue<int> q;
        for (int i = 0; i < n; i++) {
            if (inDegree[i] == 0) {
                q.push(i);
            }
        }
        
        // Stores the topological ordering
        vector<int> topoOrder;
        
        // Process vertices in topological order
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            topoOrder.push_back(u);
            
            // Reduce in-degree of all adjacent vertices
            for (int v : adj[u]) {
                if (--inDegree[v] == 0) {
                    q.push(v);
                }
            }
        }
        
        // If topological sort is not possible (graph has cycles)
        if (topoOrder.size() != n) {
            return {}; // Return empty vector to indicate cycle
        }
        
        return topoOrder;
    }
    
    // APPROACH 2: Kahn's Algorithm with cycle detection
    static pair<vector<int>, bool> topologicalSortWithCycleDetection(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<int> inDegree(n, 0);
        
        // Calculate in-degree for each vertex
        for (int u = 0; u < n; u++) {
            for (int v : adj[u]) {
                inDegree[v]++;
            }
        }
        
        queue<int> q;
        for (int i = 0; i < n; i++) {
            if (inDegree[i] == 0) {
                q.push(i);
            }
        }
        
        vector<int> topoOrder;
        int count = 0; // Count of visited vertices
        
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            topoOrder.push_back(u);
            count++;
            
            for (int v : adj[u]) {
                if (--inDegree[v] == 0) {
                    q.push(v);
                }
            }
        }
        
        // If count is less than n, there's a cycle
        bool hasCycle = (count != n);
        
        return {topoOrder, !hasCycle};
    }
    
    // VARIATION 1: Lexicographically smallest topological sort
    static vector<int> lexicographicallySmallestTopoSort(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<int> inDegree(n, 0);
        
        // Calculate in-degree for each vertex
        for (int u = 0; u < n; u++) {
            for (int v : adj[u]) {
                inDegree[v]++;
            }
        }
        
        // Use priority queue (min heap) to get smallest vertex first
        priority_queue<int, vector<int>, greater<int>> pq;
        for (int i = 0; i < n; i++) {
            if (inDegree[i] == 0) {
                pq.push(i);
            }
        }
        
        vector<int> topoOrder;
        
        while (!pq.empty()) {
            int u = pq.top();
            pq.pop();
            topoOrder.push_back(u);
            
            for (int v : adj[u]) {
                if (--inDegree[v] == 0) {
                    pq.push(v);
                }
            }
        }
        
        if (topoOrder.size() != n) {
            return {}; // Return empty vector to indicate cycle
        }
        
        return topoOrder;
    }
    
    // VARIATION 2: Minimum number of vertices to remove to make the graph acyclic
    static int minVerticesToRemoveToMakeDAG(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<int> inDegree(n, 0);
        
        // Calculate in-degree for each vertex
        for (int u = 0; u < n; u++) {
            for (int v : adj[u]) {
                inDegree[v]++;
            }
        }
        
        queue<int> q;
        for (int i = 0; i < n; i++) {
            if (inDegree[i] == 0) {
                q.push(i);
            }
        }
        
        int count = 0; // Count of vertices that can be included in topological sort
        
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            count++;
            
            for (int v : adj[u]) {
                if (--inDegree[v] == 0) {
                    q.push(v);
                }
            }
        }
        
        // Minimum vertices to remove = total vertices - vertices in topological sort
        return n - count;
    }
    
    // VARIATION 3: Find the longest path in a DAG
    static vector<int> longestPathInDAG(vector<vector<int>>& adj, vector<int>& weights, int startVertex) {
        int n = adj.size();
        
        // First check if the graph is a DAG
        vector<int> topoOrder = topologicalSort(adj);
        if (topoOrder.empty()) {
            return {}; // Not a DAG
        }
        
        // Initialize distances to negative infinity
        vector<int> dist(n, INT_MIN);
        dist[startVertex] = 0;
        
        // Initialize parent array for path reconstruction
        vector<int> parent(n, -1);
        
        // Process vertices in topological order
        for (int u : topoOrder) {
            // If the vertex is reachable
            if (dist[u] != INT_MIN) {
                for (int v : adj[u]) {
                    // If a longer path is found
                    if (dist[v] < dist[u] + weights[v]) {
                        dist[v] = dist[u] + weights[v];
                        parent[v] = u;
                    }
                }
            }
        }
        
        // Find the vertex with maximum distance
        int maxDist = INT_MIN;
        int endVertex = -1;
        
        for (int i = 0; i < n; i++) {
            if (dist[i] > maxDist) {
                maxDist = dist[i];
                endVertex = i;
            }
        }
        
        // Reconstruct the longest path
        vector<int> path;
        for (int at = endVertex; at != -1; at = parent[at]) {
            path.push_back(at);
        }
        
        // Reverse to get the path from start to end
        reverse(path.begin(), path.end());
        
        return path;
    }
};

// Graph utility functions
class GraphUtils {
public:
    // Create an adjacency list from edge list
    static vector<vector<int>> createAdjList(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n);
        for (const auto& edge : edges) {
            adj[edge[0]].push_back(edge[1]);
        }
        return adj;
    }
    
    // Print adjacency list
    static void printAdjList(const vector<vector<int>>& adj) {
        cout << "Adjacency List:" << endl;
        for (int i = 0; i < adj.size(); i++) {
            cout << i << " -> ";
            for (int neighbor : adj[i]) {
                cout << neighbor << " ";
            }
            cout << endl;
        }
        cout << endl;
    }
    
    // Print a path
    static void printPath(const vector<int>& path, const vector<int>& weights) {
        if (path.empty()) {
            cout << "No valid path" << endl;
            return;
        }
        
        cout << "Path: ";
        for (int i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i < path.size() - 1) cout << " -> ";
        }
        cout << endl;
        
        int totalWeight = 0;
        for (int node : path) {
            totalWeight += weights[node];
        }
        cout << "Total Weight: " << totalWeight << endl;
    }
};

// Test cases
int main() {
    cout << "=== KAHN'S ALGORITHM FOR TOPOLOGICAL SORT ===\n\n";
    
    // Test Case 1: Simple DAG
    cout << "Test Case 1: Simple DAG\n";
    vector<vector<int>> edges1 = {{0, 1}, {0, 2}, {1, 3}, {2, 3}};
    vector<vector<int>> adj1 = GraphUtils::createAdjList(4, edges1);
    
    GraphUtils::printAdjList(adj1);
    
    // Basic Kahn's Algorithm
    vector<int> topo1 = KahnsAlgorithm::topologicalSort(adj1);
    cout << "Topological Sort (Kahn's Algorithm): ";
    if (topo1.empty()) {
        cout << "Graph has a cycle" << endl;
    } else {
        for (int node : topo1) {
            cout << node << " ";
        }
        cout << endl;
    }
    
    // Kahn's with cycle detection
    auto [topo1_with_detection, isDAG1] = KahnsAlgorithm::topologicalSortWithCycleDetection(adj1);
    cout << "Is DAG: " << (isDAG1 ? "Yes" : "No") << endl;
    
    // Lexicographically smallest topo sort
    vector<int> lexi_topo1 = KahnsAlgorithm::lexicographicallySmallestTopoSort(adj1);
    cout << "Lexicographically Smallest Topological Sort: ";
    for (int node : lexi_topo1) {
        cout << node << " ";
    }
    cout << endl;
    
    // Test Case 2: Graph with a cycle
    cout << "\nTest Case 2: Graph with a Cycle\n";
    vector<vector<int>> edges2 = {{0, 1}, {1, 2}, {2, 0}};
    vector<vector<int>> adj2 = GraphUtils::createAdjList(3, edges2);
    
    GraphUtils::printAdjList(adj2);
    
    // Basic Kahn's Algorithm
    vector<int> topo2 = KahnsAlgorithm::topologicalSort(adj2);
    cout << "Topological Sort (Kahn's Algorithm): ";
    if (topo2.empty()) {
        cout << "Graph has a cycle" << endl;
    } else {
        for (int node : topo2) {
            cout << node << " ";
        }
        cout << endl;
    }
    
    // Number of vertices to remove to make DAG
    int min_remove2 = KahnsAlgorithm::minVerticesToRemoveToMakeDAG(adj2);
    cout << "Minimum vertices to remove to make DAG: " << min_remove2 << endl;
    
    // Test Case 3: Complex DAG with weights
    cout << "\nTest Case 3: Complex DAG with Weights\n";
    vector<vector<int>> edges3 = {
        {0, 1}, {0, 2}, {1, 3}, {1, 4},
        {2, 4}, {3, 5}, {4, 5}
    };
    vector<vector<int>> adj3 = GraphUtils::createAdjList(6, edges3);
    
    GraphUtils::printAdjList(adj3);
    
    // Node weights for longest path
    vector<int> weights3 = {5, 3, 6, 2, 4, 7};
    
    cout << "Node Weights: ";
    for (int i = 0; i < weights3.size(); i++) {
        cout << i << ":" << weights3[i] << " ";
    }
    cout << endl;
    
    // Find longest path from vertex 0
    vector<int> longest_path3 = KahnsAlgorithm::longestPathInDAG(adj3, weights3, 0);
    cout << "Longest Path from Vertex 0:" << endl;
    GraphUtils::printPath(longest_path3, weights3);
    
    // Test Case 4: Empty graph
    cout << "\nTest Case 4: Empty Graph\n";
    vector<vector<int>> adj4;
    
    // Basic Kahn's Algorithm
    vector<int> topo4 = KahnsAlgorithm::topologicalSort(adj4);
    cout << "Topological Sort (Kahn's Algorithm): ";
    if (topo4.empty()) {
        cout << "Graph has a cycle or is empty" << endl;
    } else {
        for (int node : topo4) {
            cout << node << " ";
        }
        cout << endl;
    }
    
    // Test Case 5: Large DAG
    cout << "\nTest Case 5: Large DAG\n";
    vector<vector<int>> edges5 = {
        {0, 1}, {0, 2}, {0, 3}, {1, 4}, {1, 5},
        {2, 6}, {3, 7}, {4, 8}, {5, 8}, {6, 9},
        {7, 9}, {8, 10}, {9, 10}
    };
    vector<vector<int>> adj5 = GraphUtils::createAdjList(11, edges5);
    
    // Basic Kahn's Algorithm
    vector<int> topo5 = KahnsAlgorithm::topologicalSort(adj5);
    cout << "Topological Sort (Kahn's Algorithm): ";
    for (int node : topo5) {
        cout << node << " ";
    }
    cout << endl;
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Kahn's Algorithm vs. DFS-based Topological Sort:
   - Kahn's: Uses BFS and in-degree calculations
   - DFS: Uses recursive depth-first exploration and a stack
   - Both have O(V + E) time complexity
   - Kahn's naturally detects cycles without additional data structures

2. Applications:
   - Scheduling tasks with dependencies
   - Build systems (compilation ordering)
   - Course prerequisites planning
   - Detecting circular dependencies in systems

3. Optimizations:
   - Using a priority queue for lexicographically smallest ordering
   - Early termination when detecting cycles
   - Combining with other algorithms for specific problems

4. Edge Cases:
   - Empty graph: Returns empty list
   - Graph with a cycle: Returns empty list (or indication of cycle)
   - Disconnected graph: Processes each component independently

5. Extensions:
   - Finding longest/shortest paths in DAGs
   - Minimum feedback vertex set problem
   - Layer assignment in graph drawing

COMMON MISTAKES TO AVOID:
1. Not initializing in-degree array properly
2. Incorrectly detecting cycles (all vertices should be processed in a DAG)
3. Not handling edge cases like empty graphs or disconnected components
4. Confusing Kahn's algorithm with other topological sort methods
5. Assuming the graph is already known to be a DAG

RELATED PROBLEMS:
1. Course Schedule I & II
2. Alien Dictionary
3. Minimum Height Trees
4. Parallel Courses
5. Find All Possible Recipes from Given Supplies

REAL-WORLD APPLICATIONS:
1. Dependency Resolution: Package managers like npm, pip, etc.
2. Task Scheduling: CI/CD pipelines, project management
3. Build Systems: Make, CMake, and other build tools
4. Circuit Design: Determining gate evaluation order
5. Data Processing: ETL (Extract, Transform, Load) pipelines
*/
