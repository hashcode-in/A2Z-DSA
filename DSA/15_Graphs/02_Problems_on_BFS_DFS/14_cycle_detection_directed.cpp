/*
PROBLEM: Cycle Detection in Directed Graph (DFS)
DIFFICULTY: Hard
COMPANIES: Amazon, Google, Microsoft, Facebook, LinkedIn
LEETCODE: Similar to https://leetcode.com/problems/course-schedule/

PROBLEM STATEMENT:
Given a directed graph, determine if it contains a cycle.
A cycle in a directed graph is a path of nodes where the first and last nodes are the same.

Example 1:
Input: edges = [[0,1], [1,2], [2,0]]
Output: true
Explanation: There is a cycle 0 -> 1 -> 2 -> 0

Example 2:
Input: edges = [[0,1], [1,2], [2,3]]
Output: false
Explanation: There is no cycle in the graph.

APPROACH & INTUITION:
Detecting cycles in directed graphs requires tracking nodes that are currently in the recursion stack.
We can use DFS traversal with two visited arrays:
1. A regular 'visited' array to track nodes we've already explored
2. A 'recursion stack' array to track nodes currently in the DFS call stack

When we encounter a node that's already in the recursion stack, we've found a cycle.

TIME COMPLEXITY: O(V + E) where V is the number of vertices and E is the number of edges
SPACE COMPLEXITY: O(V) for the visited and recursion stack arrays

SDE II INTERVIEW FOCUS:
- Understanding the difference between cycle detection in directed vs. undirected graphs
- Proper implementation of DFS with cycle detection
- Edge cases (disconnected components, self-loops, etc.)
- Applications of cycle detection in real-world problems

VARIATIONS:
1. Find all cycles in a directed graph
2. Count the number of cycles in a directed graph
3. Determine if a graph is a directed acyclic graph (DAG)
*/

#include <bits/stdc++.h>
using namespace std;

class CycleDetectionDirected {
public:
    // APPROACH 1: DFS with recursion stack
    static bool hasCycleDFS(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<bool> visited(n, false);
        vector<bool> recursionStack(n, false);
        
        // Check each component in case the graph is not connected
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                if (dfsCheckCycle(adj, i, visited, recursionStack)) {
                    return true; // Cycle detected
                }
            }
        }
        
        return false; // No cycle found
    }
    
private:
    // DFS helper to check for cycles
    static bool dfsCheckCycle(vector<vector<int>>& adj, int node, 
                            vector<bool>& visited, vector<bool>& recursionStack) {
        // Mark current node as visited and add to recursion stack
        visited[node] = true;
        recursionStack[node] = true;
        
        // Check all adjacent nodes
        for (int neighbor : adj[node]) {
            // If not visited, check recursively
            if (!visited[neighbor]) {
                if (dfsCheckCycle(adj, neighbor, visited, recursionStack)) {
                    return true; // Propagate the cycle detection
                }
            } 
            // If the neighbor is in the recursion stack, we found a cycle
            else if (recursionStack[neighbor]) {
                return true;
            }
        }
        
        // Remove the node from recursion stack (backtrack)
        recursionStack[node] = false;
        
        return false; // No cycle found in this DFS path
    }
    
public:
    // APPROACH 2: DFS with color states
    static bool hasCycleColors(vector<vector<int>>& adj) {
        int n = adj.size();
        
        // Colors: 0 = WHITE (unvisited), 1 = GRAY (in progress), 2 = BLACK (completed)
        vector<int> color(n, 0);
        
        for (int i = 0; i < n; i++) {
            if (color[i] == 0) {
                if (dfsColors(adj, i, color)) {
                    return true; // Cycle detected
                }
            }
        }
        
        return false; // No cycle found
    }
    
private:
    static bool dfsColors(vector<vector<int>>& adj, int node, vector<int>& color) {
        // Mark as in progress
        color[node] = 1;
        
        for (int neighbor : adj[node]) {
            // If unvisited, check recursively
            if (color[neighbor] == 0) {
                if (dfsColors(adj, neighbor, color)) {
                    return true;
                }
            } 
            // If in progress, we found a cycle
            else if (color[neighbor] == 1) {
                return true;
            }
        }
        
        // Mark as completed
        color[node] = 2;
        
        return false;
    }
    
public:
    // VARIATION 1: Find all cycles in a directed graph
    static vector<vector<int>> findAllCycles(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<bool> visited(n, false);
        vector<bool> inStack(n, false);
        vector<int> parent(n, -1);
        vector<vector<int>> allCycles;
        
        function<void(int)> dfs = [&](int node) {
            visited[node] = true;
            inStack[node] = true;
            
            for (int neighbor : adj[node]) {
                if (!visited[neighbor]) {
                    parent[neighbor] = node;
                    dfs(neighbor);
                } 
                else if (inStack[neighbor]) {
                    // Found a cycle, reconstruct it
                    vector<int> cycle;
                    cycle.push_back(neighbor);
                    for (int curr = node; curr != neighbor; curr = parent[curr]) {
                        cycle.push_back(curr);
                    }
                    cycle.push_back(neighbor); // Complete the cycle
                    
                    // Reverse to get the correct order
                    reverse(cycle.begin(), cycle.end());
                    
                    allCycles.push_back(cycle);
                }
            }
            
            inStack[node] = false;
        };
        
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                dfs(i);
            }
        }
        
        return allCycles;
    }
    
    // VARIATION 2: Count the number of cycles in a directed graph
    static int countCycles(vector<vector<int>>& adj) {
        // This is a simplified approach that counts basic cycles
        // A more accurate solution would involve algorithms like Johnson's
        
        int n = adj.size();
        vector<bool> visited(n, false);
        vector<bool> inStack(n, false);
        int cycleCount = 0;
        
        function<void(int)> dfs = [&](int node) {
            visited[node] = true;
            inStack[node] = true;
            
            for (int neighbor : adj[node]) {
                if (!visited[neighbor]) {
                    dfs(neighbor);
                } 
                else if (inStack[neighbor]) {
                    // Found a cycle
                    cycleCount++;
                }
            }
            
            inStack[node] = false;
        };
        
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                dfs(i);
            }
        }
        
        // Note: This count may not be accurate for all graphs
        // as it may count some cycles multiple times
        return cycleCount;
    }
    
    // VARIATION 3: Determine if a graph is a directed acyclic graph (DAG)
    static bool isDAG(vector<vector<int>>& adj) {
        // A graph is a DAG if and only if it doesn't contain a cycle
        return !hasCycleDFS(adj);
    }
    
    // ADDITIONAL: Topological sort (only works for DAGs)
    static vector<int> topologicalSort(vector<vector<int>>& adj) {
        int n = adj.size();
        
        // Check if it's a DAG first
        if (!isDAG(adj)) {
            return {}; // Not a DAG, can't perform topological sort
        }
        
        vector<bool> visited(n, false);
        stack<int> order;
        
        function<void(int)> dfs = [&](int node) {
            visited[node] = true;
            
            for (int neighbor : adj[node]) {
                if (!visited[neighbor]) {
                    dfs(neighbor);
                }
            }
            
            order.push(node);
        };
        
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                dfs(i);
            }
        }
        
        vector<int> result;
        while (!order.empty()) {
            result.push_back(order.top());
            order.pop();
        }
        
        return result;
    }
};

// Utility for creating a graph from edge list
class GraphBuilder {
public:
    static vector<vector<int>> buildDirectedGraph(int n, const vector<vector<int>>& edges) {
        vector<vector<int>> adj(n);
        
        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            adj[u].push_back(v);
        }
        
        return adj;
    }
    
    static void printGraph(const vector<vector<int>>& adj) {
        cout << "Graph Adjacency List:" << endl;
        for (int i = 0; i < adj.size(); i++) {
            cout << i << " -> ";
            for (int neighbor : adj[i]) {
                cout << neighbor << " ";
            }
            cout << endl;
        }
    }
    
    static void printCycle(const vector<int>& cycle) {
        cout << "Cycle: ";
        for (int node : cycle) {
            cout << node << " -> ";
        }
        cout << "end" << endl;
    }
};

// Test cases
int main() {
    cout << "=== CYCLE DETECTION IN DIRECTED GRAPH ===\n\n";
    
    // Test Case 1: Graph with a cycle
    cout << "Test Case 1: Graph with a cycle\n";
    vector<vector<int>> edges1 = {{0, 1}, {1, 2}, {2, 0}};
    vector<vector<int>> adj1 = GraphBuilder::buildDirectedGraph(3, edges1);
    
    GraphBuilder::printGraph(adj1);
    
    cout << "Has Cycle (DFS): " << (CycleDetectionDirected::hasCycleDFS(adj1) ? "Yes" : "No") << "\n";
    cout << "Has Cycle (Colors): " << (CycleDetectionDirected::hasCycleColors(adj1) ? "Yes" : "No") << "\n";
    cout << "Is DAG: " << (CycleDetectionDirected::isDAG(adj1) ? "Yes" : "No") << "\n\n";
    
    // Test Case 2: Graph without a cycle (DAG)
    cout << "Test Case 2: Graph without a cycle (DAG)\n";
    vector<vector<int>> edges2 = {{0, 1}, {1, 2}, {2, 3}};
    vector<vector<int>> adj2 = GraphBuilder::buildDirectedGraph(4, edges2);
    
    GraphBuilder::printGraph(adj2);
    
    cout << "Has Cycle: " << (CycleDetectionDirected::hasCycleDFS(adj2) ? "Yes" : "No") << "\n";
    cout << "Is DAG: " << (CycleDetectionDirected::isDAG(adj2) ? "Yes" : "No") << "\n";
    
    // Topological sort
    vector<int> topoOrder = CycleDetectionDirected::topologicalSort(adj2);
    cout << "Topological Sort: ";
    for (int node : topoOrder) {
        cout << node << " ";
    }
    cout << "\n\n";
    
    // Test Case 3: Complex graph with multiple cycles
    cout << "Test Case 3: Complex graph with multiple cycles\n";
    vector<vector<int>> edges3 = {
        {0, 1}, {1, 2}, {2, 0},  // First cycle
        {3, 4}, {4, 5}, {5, 3},  // Second cycle
        {0, 3}, {2, 4}           // Connections between cycles
    };
    vector<vector<int>> adj3 = GraphBuilder::buildDirectedGraph(6, edges3);
    
    GraphBuilder::printGraph(adj3);
    
    cout << "Has Cycle: " << (CycleDetectionDirected::hasCycleDFS(adj3) ? "Yes" : "No") << "\n";
    
    cout << "All Cycles:\n";
    vector<vector<int>> allCycles = CycleDetectionDirected::findAllCycles(adj3);
    for (const auto& cycle : allCycles) {
        GraphBuilder::printCycle(cycle);
    }
    
    cout << "Number of Cycles: " << CycleDetectionDirected::countCycles(adj3) << "\n\n";
    
    // Test Case 4: Self-loop
    cout << "Test Case 4: Self-loop\n";
    vector<vector<int>> edges4 = {{0, 1}, {1, 2}, {2, 2}}; // Self-loop at node 2
    vector<vector<int>> adj4 = GraphBuilder::buildDirectedGraph(3, edges4);
    
    GraphBuilder::printGraph(adj4);
    
    cout << "Has Cycle: " << (CycleDetectionDirected::hasCycleDFS(adj4) ? "Yes" : "No") << "\n\n";
    
    // Test Case 5: Disconnected components
    cout << "Test Case 5: Disconnected components\n";
    vector<vector<int>> edges5 = {
        {0, 1}, {1, 2},        // First component (no cycle)
        {3, 4}, {4, 5}, {5, 3} // Second component (with cycle)
    };
    vector<vector<int>> adj5 = GraphBuilder::buildDirectedGraph(6, edges5);
    
    GraphBuilder::printGraph(adj5);
    
    cout << "Has Cycle: " << (CycleDetectionDirected::hasCycleDFS(adj5) ? "Yes" : "No") << "\n";
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Cycle Detection in Directed vs. Undirected Graphs:
   - Directed: Need to track recursion stack or use color states
   - Undirected: Simply track visited nodes, checking for non-parent neighbors

2. Applications of Cycle Detection:
   - Deadlock detection in operating systems
   - Dependency resolution (e.g., package managers)
   - Circuit analysis
   - Scheduling algorithms
   - Garbage collection (cycle detection in reference graphs)

3. Time and Space Complexity:
   - Time: O(V + E) for standard cycle detection
   - Space: O(V) for the visited and recursion stack arrays
   - For finding all cycles: potentially exponential in worst case

4. Edge Cases to Consider:
   - Disconnected components
   - Self-loops
   - Parallel edges
   - Empty graph
   - Single node graph

5. Related Algorithms:
   - Topological sort (only works on DAGs)
   - Tarjan's algorithm for strongly connected components
   - Johnson's algorithm for finding all elementary cycles

COMMON MISTAKES TO AVOID:
1. Not distinguishing between recursion stack and visited array
2. Not handling disconnected components
3. Incorrectly detecting cycles in directed graphs using undirected graph techniques
4. Not resetting the recursion stack when backtracking
5. Confusing strongly connected components with cycles

RELATED PROBLEMS:
1. Course Schedule I & II (LeetCode)
2. Redundant Connection II (LeetCode)
3. Minimum Number of Vertices to Reach All Nodes
4. Critical Connections in a Network (similar to bridge finding)
5. Safe States (nodes not part of any cycle)

REAL-WORLD APPLICATIONS:
1. Dependency Management: Detecting circular dependencies in software
2. Deadlock Detection: Finding cycles in resource allocation graphs
3. Network Analysis: Detecting routing loops in computer networks
4. Compiler Design: Checking for circular imports/includes
5. Process Scheduling: Ensuring no cyclic dependencies in task scheduling
*/
