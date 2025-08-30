/*
PROBLEM: Cycle Detection in Directed Graph (BFS)
DIFFICULTY: Hard
COMPANIES: Amazon, Google, Microsoft, Facebook, Twitter
LEETCODE: Similar to https://leetcode.com/problems/course-schedule/

PROBLEM STATEMENT:
Given a directed graph, detect if it contains a cycle using BFS-based approach.
A cycle in a directed graph is a path that starts and ends at the same vertex, 
with at least one edge in the path.

Example 1:
Input: edges = [[0,1], [1,2], [2,0]]
Output: true
Explanation: There is a cycle 0 -> 1 -> 2 -> 0

Example 2:
Input: edges = [[0,1], [1,2], [2,3]]
Output: false
Explanation: There is no cycle in the graph.

APPROACH & INTUITION:
For detecting cycles in directed graphs using BFS, we can use Kahn's algorithm for topological sorting:
1. Calculate in-degree for each vertex
2. Start with vertices having in-degree 0 (no incoming edges)
3. Remove these vertices and their outgoing edges, updating in-degrees
4. If all vertices can be removed (topological sort is complete), there's no cycle
5. If some vertices remain (topological sort is incomplete), there's a cycle

TIME COMPLEXITY: O(V + E) where V is the number of vertices and E is the number of edges
SPACE COMPLEXITY: O(V) for the queue and in-degree array

SDE II INTERVIEW FOCUS:
- Understanding the difference between cycle detection in directed vs. undirected graphs
- Applying Kahn's algorithm for cycle detection
- Handling edge cases (disconnected components, self-loops)
- Variations and applications of cycle detection

VARIATIONS:
1. Identifying all cycles in a directed graph
2. Finding the minimum number of edges to remove to make a graph acyclic
3. Determining if a vertex is part of a cycle
*/

#include <bits/stdc++.h>
using namespace std;

class CycleDetectionDirectedBFS {
public:
    // APPROACH 1: Basic cycle detection using Kahn's algorithm (BFS)
    static bool hasCycle(vector<vector<int>>& adj) {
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
        
        int visitedCount = 0; // Count of visited vertices
        
        // Process vertices in topological order
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            visitedCount++;
            
            // Reduce in-degree of all adjacent vertices
            for (int v : adj[u]) {
                if (--inDegree[v] == 0) {
                    q.push(v);
                }
            }
        }
        
        // If topological sort couldn't visit all vertices, there's a cycle
        return visitedCount != n;
    }
    
    // APPROACH 2: Cycle detection with identifying vertices in the cycle
    static pair<bool, vector<int>> findCycleVertices(vector<vector<int>>& adj) {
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
        
        vector<bool> removed(n, false); // Track removed vertices
        
        // Process vertices in topological order
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            removed[u] = true;
            
            // Reduce in-degree of all adjacent vertices
            for (int v : adj[u]) {
                if (--inDegree[v] == 0) {
                    q.push(v);
                }
            }
        }
        
        // Collect vertices that are part of a cycle
        vector<int> cycleVertices;
        for (int i = 0; i < n; i++) {
            if (!removed[i]) {
                cycleVertices.push_back(i);
            }
        }
        
        return {!cycleVertices.empty(), cycleVertices};
    }
    
    // APPROACH 3: Find a specific cycle in the graph
    static vector<int> findCycle(vector<vector<int>>& adj) {
        int n = adj.size();
        
        // First, identify vertices in cycles
        auto [hasCycle, cycleVertices] = findCycleVertices(adj);
        
        if (!hasCycle) {
            return {}; // No cycle found
        }
        
        // Perform DFS from one of the cycle vertices to find a complete cycle
        int startVertex = cycleVertices[0];
        vector<bool> visited(n, false);
        vector<int> parent(n, -1);
        stack<int> s;
        
        visited[startVertex] = true;
        s.push(startVertex);
        
        // Using DFS to find a back edge (which indicates a cycle)
        int cycleEnd = -1, cycleStart = -1;
        
        while (!s.empty() && cycleEnd == -1) {
            int u = s.top();
            s.pop();
            
            for (int v : adj[u]) {
                if (!visited[v]) {
                    visited[v] = true;
                    parent[v] = u;
                    s.push(v);
                } else if (find(cycleVertices.begin(), cycleVertices.end(), v) != cycleVertices.end()) {
                    // Found a back edge to a vertex in the cycle
                    cycleStart = v;
                    cycleEnd = u;
                    break;
                }
            }
        }
        
        if (cycleEnd == -1) {
            return {}; // Couldn't find a complete cycle
        }
        
        // Reconstruct the cycle
        vector<int> cycle = {cycleStart};
        for (int at = cycleEnd; at != cycleStart; at = parent[at]) {
            cycle.push_back(at);
        }
        cycle.push_back(cycleStart); // Complete the cycle
        
        // Reverse to get the cycle in the correct order
        reverse(cycle.begin(), cycle.end());
        
        return cycle;
    }
    
    // VARIATION 1: Minimum number of edges to remove to make the graph acyclic
    static int minEdgesToRemove(vector<vector<int>>& adj) {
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
        
        int edgesRemoved = 0;
        int visitedCount = 0;
        
        // Process vertices in topological order
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            visitedCount++;
            
            // Reduce in-degree of all adjacent vertices
            for (int v : adj[u]) {
                if (--inDegree[v] == 0) {
                    q.push(v);
                }
            }
        }
        
        // Find the minimum feedback arc set size
        // For each vertex remaining in the cycle, remove one outgoing edge
        vector<bool> visited(n, false);
        
        for (int i = 0; i < n; i++) {
            if (inDegree[i] > 0) {
                // This vertex is part of a cycle
                for (int v : adj[i]) {
                    if (inDegree[v] > 0 && !visited[v]) {
                        // Remove this edge
                        edgesRemoved++;
                        visited[v] = true;
                        inDegree[v]--;
                        
                        // If removing this edge breaks the cycle
                        if (inDegree[v] == 0) {
                            break;
                        }
                    }
                }
            }
        }
        
        return edgesRemoved;
    }
    
    // VARIATION 2: Check if a vertex is part of a cycle
    static vector<bool> verticesInCycle(vector<vector<int>>& adj) {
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
        
        vector<bool> isInCycle(n, true); // Assume all vertices are in a cycle initially
        
        // Process vertices in topological order
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            isInCycle[u] = false; // This vertex is not in a cycle
            
            // Reduce in-degree of all adjacent vertices
            for (int v : adj[u]) {
                if (--inDegree[v] == 0) {
                    q.push(v);
                }
            }
        }
        
        return isInCycle;
    }
    
    // VARIATION 3: Count the number of distinct cycles
    static int countCycles(vector<vector<int>>& adj) {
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
        
        // Process vertices in topological order
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            
            // Reduce in-degree of all adjacent vertices
            for (int v : adj[u]) {
                if (--inDegree[v] == 0) {
                    q.push(v);
                }
            }
        }
        
        // Count the number of remaining edges in the graph
        // Each edge in the remaining graph is part of a cycle
        int remainingEdges = 0;
        for (int u = 0; u < n; u++) {
            if (inDegree[u] > 0) { // This vertex is part of a cycle
                for (int v : adj[u]) {
                    if (inDegree[v] > 0) { // This edge is part of a cycle
                        remainingEdges++;
                    }
                }
            }
        }
        
        // In a strongly connected component, the number of cycles is approximately
        // the number of edges minus the number of vertices plus 1
        int remainingVertices = 0;
        for (int i = 0; i < n; i++) {
            if (inDegree[i] > 0) {
                remainingVertices++;
            }
        }
        
        return max(0, remainingEdges - remainingVertices + 1);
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
    
    // Print a cycle
    static void printCycle(const vector<int>& cycle) {
        if (cycle.empty()) {
            cout << "No cycle found" << endl;
            return;
        }
        
        cout << "Cycle: ";
        for (int i = 0; i < cycle.size(); i++) {
            cout << cycle[i];
            if (i < cycle.size() - 1) cout << " -> ";
        }
        cout << endl;
    }
    
    // Print vertices in cycle
    static void printVerticesInCycle(const vector<bool>& isInCycle) {
        cout << "Vertices in Cycle: ";
        for (int i = 0; i < isInCycle.size(); i++) {
            if (isInCycle[i]) {
                cout << i << " ";
            }
        }
        cout << endl;
    }
};

// Test cases
int main() {
    cout << "=== CYCLE DETECTION IN DIRECTED GRAPH (BFS) ===\n\n";
    
    // Test Case 1: Simple cycle
    cout << "Test Case 1: Simple Cycle\n";
    vector<vector<int>> edges1 = {{0, 1}, {1, 2}, {2, 0}};
    vector<vector<int>> adj1 = GraphUtils::createAdjList(3, edges1);
    
    GraphUtils::printAdjList(adj1);
    
    bool hasCycle1 = CycleDetectionDirectedBFS::hasCycle(adj1);
    cout << "Has Cycle: " << (hasCycle1 ? "Yes" : "No") << endl;
    
    // Find vertices in the cycle
    auto [_, cycleVertices1] = CycleDetectionDirectedBFS::findCycleVertices(adj1);
    cout << "Vertices in Cycle: ";
    for (int v : cycleVertices1) {
        cout << v << " ";
    }
    cout << endl;
    
    // Find a specific cycle
    vector<int> cycle1 = CycleDetectionDirectedBFS::findCycle(adj1);
    GraphUtils::printCycle(cycle1);
    
    // Test Case 2: No cycle (DAG)
    cout << "\nTest Case 2: No Cycle (DAG)\n";
    vector<vector<int>> edges2 = {{0, 1}, {1, 2}, {2, 3}};
    vector<vector<int>> adj2 = GraphUtils::createAdjList(4, edges2);
    
    GraphUtils::printAdjList(adj2);
    
    bool hasCycle2 = CycleDetectionDirectedBFS::hasCycle(adj2);
    cout << "Has Cycle: " << (hasCycle2 ? "Yes" : "No") << endl;
    
    // Test Case 3: Multiple cycles
    cout << "\nTest Case 3: Multiple Cycles\n";
    vector<vector<int>> edges3 = {
        {0, 1}, {1, 2}, {2, 0},  // First cycle
        {3, 4}, {4, 5}, {5, 3},  // Second cycle
        {0, 3}                   // Connection between cycles
    };
    vector<vector<int>> adj3 = GraphUtils::createAdjList(6, edges3);
    
    GraphUtils::printAdjList(adj3);
    
    bool hasCycle3 = CycleDetectionDirectedBFS::hasCycle(adj3);
    cout << "Has Cycle: " << (hasCycle3 ? "Yes" : "No") << endl;
    
    // Check which vertices are part of a cycle
    vector<bool> inCycle3 = CycleDetectionDirectedBFS::verticesInCycle(adj3);
    GraphUtils::printVerticesInCycle(inCycle3);
    
    // Count the number of distinct cycles
    int cycleCount3 = CycleDetectionDirectedBFS::countCycles(adj3);
    cout << "Number of Distinct Cycles (Estimate): " << cycleCount3 << endl;
    
    // Test Case 4: Complex graph with cycles
    cout << "\nTest Case 4: Complex Graph with Cycles\n";
    vector<vector<int>> edges4 = {
        {0, 1}, {1, 2}, {2, 3}, {3, 0},  // Cycle: 0->1->2->3->0
        {2, 4}, {4, 5}, {5, 6}, {6, 4},  // Cycle: 4->5->6->4
        {3, 5}, {7, 8}, {8, 9}, {9, 7}   // Cycle: 7->8->9->7
    };
    vector<vector<int>> adj4 = GraphUtils::createAdjList(10, edges4);
    
    bool hasCycle4 = CycleDetectionDirectedBFS::hasCycle(adj4);
    cout << "Has Cycle: " << (hasCycle4 ? "Yes" : "No") << endl;
    
    // Minimum edges to remove to make the graph acyclic
    int minEdges4 = CycleDetectionDirectedBFS::minEdgesToRemove(adj4);
    cout << "Minimum Edges to Remove: " << minEdges4 << endl;
    
    // Test Case 5: Empty graph
    cout << "\nTest Case 5: Empty Graph\n";
    vector<vector<int>> adj5;
    
    bool hasCycle5 = CycleDetectionDirectedBFS::hasCycle(adj5);
    cout << "Has Cycle: " << (hasCycle5 ? "Yes" : "No") << endl;
    
    // Test Case 6: Single node with self-loop
    cout << "\nTest Case 6: Single Node with Self-loop\n";
    vector<vector<int>> edges6 = {{0, 0}};
    vector<vector<int>> adj6 = GraphUtils::createAdjList(1, edges6);
    
    GraphUtils::printAdjList(adj6);
    
    bool hasCycle6 = CycleDetectionDirectedBFS::hasCycle(adj6);
    cout << "Has Cycle: " << (hasCycle6 ? "Yes" : "No") << endl;
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Cycle Detection Techniques:
   - Kahn's algorithm (BFS-based) approach used here
   - DFS-based approach (with three states: unvisited, in-progress, processed)
   - Union-Find (for undirected graphs only)

2. Applications:
   - Detecting deadlocks in operating systems
   - Finding circular dependencies in software packages
   - Cycle detection in financial transactions to prevent fraud
   - Identifying infinite loops in workflow systems

3. Time and Space Complexity:
   - Time: O(V + E) for both BFS and DFS approaches
   - Space: O(V) for the queue/stack and visited array

4. Edge Cases:
   - Empty graph: No cycles
   - Self-loops: Considered as cycles
   - Disconnected components: Need to check each component

5. Optimization Techniques:
   - Early termination when a cycle is found
   - Using colors or states to track progress
   - Tarjan's algorithm for finding strongly connected components

COMMON MISTAKES TO AVOID:
1. Not handling all components in a disconnected graph
2. Confusing directed and undirected cycle detection
3. Incorrectly tracking visited vertices
4. Not identifying self-loops as cycles
5. Inefficient cycle extraction from the graph

RELATED PROBLEMS:
1. Course Schedule I & II
2. Alien Dictionary
3. Minimum Height Trees
4. Redundant Connection II
5. Critical Connections in a Network

REAL-WORLD APPLICATIONS:
1. Dependency Resolution: Detecting circular dependencies in build systems
2. Deadlock Detection: Identifying potential deadlocks in operating systems
3. Financial Systems: Detecting fraudulent circular transactions
4. Network Analysis: Finding routing loops in computer networks
5. Version Control: Detecting merge conflicts and dependency cycles
*/
