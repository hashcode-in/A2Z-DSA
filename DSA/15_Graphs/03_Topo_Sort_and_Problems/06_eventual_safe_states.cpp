/*
PROBLEM: Find Eventual Safe States
DIFFICULTY: Medium
COMPANIES: Google, Amazon, Facebook, Microsoft
LEETCODE: https://leetcode.com/problems/find-eventual-safe-states/

PROBLEM STATEMENT:
In a directed graph, we start at some nodes and every turn, we walk along a directed edge of the graph.
If we reach a terminal node (a node with no outgoing edges), we stop.

We define a node to be a safe node if from that node, we can eventually walk to a terminal node.
More specifically, there exists a natural number k such that after exactly k steps, we are guaranteed to
reach a terminal node no matter what the starting node is.

Return an array containing all the safe nodes of the graph. The answer should be sorted in ascending order.

Example:
Input: graph = [[1,2],[2,3],[5],[0],[5],[]]
Output: [2,4,5]
Explanation:
- Node 5 is a terminal node, so it's a safe node.
- Node 2 can reach node 5, so it's a safe node.
- Node 4 can reach node 5, so it's a safe node.
- Node 0 has an edge to node 1, which leads to node 0 in a cycle, so it's not a safe node.
- Node 1 is in a cycle with node 0, so it's not a safe node.
- Node 3 leads to node 0, which is in a cycle, so it's not a safe node.

APPROACH & INTUITION:
This problem is about finding nodes that don't belong to or lead to cycles in the graph.
We can solve this using:

1. DFS with Three-Color Marking:
   - White (0): Node not processed yet
   - Gray (1): Node is being processed (in the current DFS path)
   - Black (2): Node is completely processed
   If a node is part of a cycle or leads to a cycle, it's not a safe node.

2. Reverse Graph + Topological Sort:
   - Reverse the edges of the graph
   - Perform topological sort starting from terminal nodes
   - Nodes that can be included in the topological sort are safe nodes

TIME COMPLEXITY: O(V + E) where V is the number of vertices and E is the number of edges
SPACE COMPLEXITY: O(V) for the visited and result arrays

SDE II INTERVIEW FOCUS:
- Understanding directed graph cycle detection
- Recognizing the relationship between safe nodes and absence of cycles
- Implementing efficient cycle detection algorithms
- Handling edge cases (empty graph, single node)

VARIATIONS:
1. Find the minimum number of edges to remove to make all nodes safe
2. Determine if a path exists from one node to another that only goes through safe nodes
3. Count the number of safe nodes reachable from each node
*/

#include <bits/stdc++.h>
using namespace std;

class EventualSafeStates {
public:
    // APPROACH 1: DFS with Three-Color Marking
    static vector<int> findSafeNodes_DFS(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<int> color(n, 0);  // 0: white, 1: gray, 2: black
        vector<int> safeNodes;
        
        for (int i = 0; i < n; i++) {
            if (isSafe_DFS(graph, i, color)) {
                safeNodes.push_back(i);
            }
        }
        
        return safeNodes;
    }
    
private:
    // Helper function to check if a node is safe using DFS
    static bool isSafe_DFS(vector<vector<int>>& graph, int node, vector<int>& color) {
        // If already processed and determined to be safe/unsafe
        if (color[node] > 0) {
            return color[node] == 2;  // Black nodes are safe
        }
        
        // Mark as gray (being processed)
        color[node] = 1;
        
        // Check all neighbors
        for (int neighbor : graph[node]) {
            // If the neighbor is gray (cycle detected) or leads to a cycle
            if (color[neighbor] == 1 || !isSafe_DFS(graph, neighbor, color)) {
                return false;
            }
        }
        
        // Mark as black (safe node)
        color[node] = 2;
        return true;
    }
    
public:
    // APPROACH 2: Reverse Graph + Topological Sort (BFS)
    static vector<int> findSafeNodes_BFS(vector<vector<int>>& graph) {
        int n = graph.size();
        
        // Create a reverse graph and count out-degrees
        vector<vector<int>> reverseGraph(n);
        vector<int> outDegree(n, 0);
        
        for (int i = 0; i < n; i++) {
            outDegree[i] = graph[i].size();
            for (int neighbor : graph[i]) {
                reverseGraph[neighbor].push_back(i);
            }
        }
        
        // Start with terminal nodes (out-degree = 0)
        queue<int> q;
        for (int i = 0; i < n; i++) {
            if (outDegree[i] == 0) {
                q.push(i);
            }
        }
        
        // Process nodes in topological order
        vector<bool> isSafe(n, false);
        while (!q.empty()) {
            int node = q.front();
            q.pop();
            isSafe[node] = true;  // Mark as safe
            
            // Process nodes that can reach this safe node
            for (int neighbor : reverseGraph[node]) {
                if (--outDegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }
        
        // Collect safe nodes in ascending order
        vector<int> safeNodes;
        for (int i = 0; i < n; i++) {
            if (isSafe[i]) {
                safeNodes.push_back(i);
            }
        }
        
        return safeNodes;
    }
    
    // VARIATION 1: Find the minimum number of edges to remove to make all nodes safe
    static int minEdgesToRemove(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<int> color(n, 0);  // 0: white, 1: gray, 2: black
        vector<bool> isCyclic(n, false);
        vector<pair<int, int>> cyclicEdges;
        
        // First, identify cyclic nodes using DFS
        for (int i = 0; i < n; i++) {
            if (color[i] == 0) {
                vector<int> path;
                dfsCyclicNodes(graph, i, color, isCyclic, path, cyclicEdges);
            }
        }
        
        // Count minimum edges to remove
        unordered_set<pair<int, int>, PairHash> uniqueEdges;
        for (const auto& edge : cyclicEdges) {
            uniqueEdges.insert(edge);
        }
        
        return uniqueEdges.size();
    }
    
private:
    // Hash function for pairs
    struct PairHash {
        template <class T1, class T2>
        size_t operator()(const pair<T1, T2>& p) const {
            auto hash1 = hash<T1>{}(p.first);
            auto hash2 = hash<T2>{}(p.second);
            return hash1 ^ hash2;
        }
    };
    
    // Helper function to find cyclic nodes
    static bool dfsCyclicNodes(vector<vector<int>>& graph, int node, vector<int>& color, 
                               vector<bool>& isCyclic, vector<int>& path, 
                               vector<pair<int, int>>& cyclicEdges) {
        color[node] = 1;  // Gray
        path.push_back(node);
        
        for (int neighbor : graph[node]) {
            if (color[neighbor] == 0) {
                if (dfsCyclicNodes(graph, neighbor, color, isCyclic, path, cyclicEdges)) {
                    // Edge is part of a cycle
                    cyclicEdges.push_back({node, neighbor});
                    isCyclic[node] = true;
                    return true;
                }
            } else if (color[neighbor] == 1) {
                // Found a back edge (cycle)
                int cycleStart = 0;
                for (int i = 0; i < path.size(); i++) {
                    if (path[i] == neighbor) {
                        cycleStart = i;
                        break;
                    }
                }
                
                // Mark all nodes in the cycle
                for (int i = cycleStart; i < path.size(); i++) {
                    isCyclic[path[i]] = true;
                    if (i < path.size() - 1) {
                        cyclicEdges.push_back({path[i], path[i + 1]});
                    }
                }
                cyclicEdges.push_back({node, neighbor});
                return true;
            }
        }
        
        color[node] = 2;  // Black
        path.pop_back();
        return false;
    }
    
public:
    // VARIATION 2: Check if a path exists from start to end using only safe nodes
    static bool pathThroughSafeNodes(vector<vector<int>>& graph, int start, int end) {
        int n = graph.size();
        vector<int> color(n, 0);  // 0: white, 1: gray, 2: black
        
        // First, identify all safe nodes
        vector<bool> isSafe(n, false);
        for (int i = 0; i < n; i++) {
            if (color[i] == 0) {
                isSafe_DFS_Helper(graph, i, color, isSafe);
            }
        }
        
        // If either start or end is not safe, no path exists
        if (!isSafe[start] || !isSafe[end]) {
            return false;
        }
        
        // BFS to find a path through safe nodes
        queue<int> q;
        vector<bool> visited(n, false);
        q.push(start);
        visited[start] = true;
        
        while (!q.empty()) {
            int node = q.front();
            q.pop();
            
            if (node == end) {
                return true;  // Found a path
            }
            
            for (int neighbor : graph[node]) {
                if (isSafe[neighbor] && !visited[neighbor]) {
                    q.push(neighbor);
                    visited[neighbor] = true;
                }
            }
        }
        
        return false;  // No path found
    }
    
private:
    // Helper function to identify safe nodes
    static bool isSafe_DFS_Helper(vector<vector<int>>& graph, int node, vector<int>& color, vector<bool>& isSafe) {
        // If already processed
        if (color[node] > 0) {
            return color[node] == 2;
        }
        
        color[node] = 1;  // Gray
        
        for (int neighbor : graph[node]) {
            if (color[neighbor] == 1 || !isSafe_DFS_Helper(graph, neighbor, color, isSafe)) {
                return false;
            }
        }
        
        color[node] = 2;  // Black
        isSafe[node] = true;
        return true;
    }
    
public:
    // VARIATION 3: Count safe nodes reachable from each node
    static vector<int> countReachableSafeNodes(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<int> color(n, 0);  // 0: white, 1: gray, 2: black
        
        // First, identify all safe nodes
        vector<bool> isSafe(n, false);
        for (int i = 0; i < n; i++) {
            if (color[i] == 0) {
                isSafe_DFS_Helper(graph, i, color, isSafe);
            }
        }
        
        // BFS from each node to count reachable safe nodes
        vector<int> safeCount(n, 0);
        for (int i = 0; i < n; i++) {
            queue<int> q;
            vector<bool> visited(n, false);
            q.push(i);
            visited[i] = true;
            
            while (!q.empty()) {
                int node = q.front();
                q.pop();
                
                if (isSafe[node]) {
                    safeCount[i]++;
                }
                
                for (int neighbor : graph[node]) {
                    if (!visited[neighbor]) {
                        q.push(neighbor);
                        visited[neighbor] = true;
                    }
                }
            }
        }
        
        return safeCount;
    }
};

// Graph utility functions
class GraphUtils {
public:
    // Print a vector
    static void printVector(const vector<int>& vec) {
        cout << "[";
        for (int i = 0; i < vec.size(); i++) {
            cout << vec[i];
            if (i < vec.size() - 1) cout << ",";
        }
        cout << "]" << endl;
    }
    
    // Create an adjacency list from a leetcode-style graph representation
    static vector<vector<int>> createAdjList(const vector<vector<int>>& graph) {
        return graph;
    }
    
    // Print a graph
    static void printGraph(const vector<vector<int>>& graph) {
        cout << "Graph Adjacency List:" << endl;
        for (int i = 0; i < graph.size(); i++) {
            cout << i << " -> ";
            for (int j = 0; j < graph[i].size(); j++) {
                cout << graph[i][j];
                if (j < graph[i].size() - 1) cout << ",";
            }
            cout << endl;
        }
        cout << endl;
    }
};

// Test cases
int main() {
    cout << "=== FIND EVENTUAL SAFE STATES ===\n\n";
    
    // Test Case 1: Basic example
    cout << "Test Case 1: Basic example\n";
    vector<vector<int>> graph1 = {
        {1, 2},   // 0 -> 1, 2
        {2, 3},   // 1 -> 2, 3
        {5},      // 2 -> 5
        {0},      // 3 -> 0
        {5},      // 4 -> 5
        {}        // 5 (terminal node)
    };
    
    GraphUtils::printGraph(graph1);
    
    cout << "Safe Nodes (DFS): ";
    GraphUtils::printVector(EventualSafeStates::findSafeNodes_DFS(graph1));
    
    cout << "Safe Nodes (BFS): ";
    GraphUtils::printVector(EventualSafeStates::findSafeNodes_BFS(graph1));
    
    // Test Case 2: All nodes are terminal (safe)
    cout << "\nTest Case 2: All nodes are terminal\n";
    vector<vector<int>> graph2 = {
        {},  // 0
        {},  // 1
        {},  // 2
        {}   // 3
    };
    
    GraphUtils::printGraph(graph2);
    
    cout << "Safe Nodes (DFS): ";
    GraphUtils::printVector(EventualSafeStates::findSafeNodes_DFS(graph2));
    
    // Test Case 3: Cycle in the graph
    cout << "\nTest Case 3: Cycle in the graph\n";
    vector<vector<int>> graph3 = {
        {1},      // 0 -> 1
        {2},      // 1 -> 2
        {0},      // 2 -> 0 (cycle)
        {4},      // 3 -> 4
        {}        // 4 (terminal node)
    };
    
    GraphUtils::printGraph(graph3);
    
    cout << "Safe Nodes (DFS): ";
    GraphUtils::printVector(EventualSafeStates::findSafeNodes_DFS(graph3));
    
    // Test minimum edges to remove
    cout << "Minimum edges to remove: " << EventualSafeStates::minEdgesToRemove(graph3) << endl;
    
    // Test Case 4: Path through safe nodes
    cout << "\nTest Case 4: Path through safe nodes\n";
    vector<vector<int>> graph4 = {
        {1, 2},   // 0 -> 1, 2
        {3},      // 1 -> 3
        {5},      // 2 -> 5
        {4},      // 3 -> 4
        {5},      // 4 -> 5
        {}        // 5 (terminal node)
    };
    
    GraphUtils::printGraph(graph4);
    
    cout << "Safe Nodes (DFS): ";
    GraphUtils::printVector(EventualSafeStates::findSafeNodes_DFS(graph4));
    
    int start = 0, end = 5;
    cout << "Path from " << start << " to " << end << " through safe nodes: " 
         << (EventualSafeStates::pathThroughSafeNodes(graph4, start, end) ? "Exists" : "Does not exist") << endl;
    
    // Test Case 5: Count reachable safe nodes
    cout << "\nTest Case 5: Count reachable safe nodes\n";
    vector<int> safeCount = EventualSafeStates::countReachableSafeNodes(graph4);
    
    cout << "Safe nodes reachable from each node: ";
    GraphUtils::printVector(safeCount);
    
    // Test Case 6: Complex graph with multiple cycles
    cout << "\nTest Case 6: Complex graph with multiple cycles\n";
    vector<vector<int>> graph6 = {
        {1, 2},   // 0 -> 1, 2
        {2, 3},   // 1 -> 2, 3
        {4, 5},   // 2 -> 4, 5
        {6},      // 3 -> 6
        {7},      // 4 -> 7
        {4},      // 5 -> 4 (cycle with 4)
        {7},      // 6 -> 7
        {8},      // 7 -> 8
        {9},      // 8 -> 9
        {6}       // 9 -> 6 (cycle with 6, 7, 8, 9)
    };
    
    cout << "Safe Nodes (DFS): ";
    GraphUtils::printVector(EventualSafeStates::findSafeNodes_DFS(graph6));
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Problem Analysis:
   - Safe nodes are those that don't lead to cycles and eventually reach terminal nodes
   - This is essentially identifying nodes that are not part of a cycle and don't lead to cycles
   - Terminal nodes are vertices with zero outgoing edges

2. Approach Comparison:
   - DFS with three-color marking is intuitive and directly identifies cycles
   - Reverse graph + topological sort is an alternative approach that starts from terminal nodes
   - Both approaches have O(V + E) time complexity but may perform differently on different graph structures

3. Edge Cases:
   - Empty graph (all nodes are terminal and safe)
   - Graph with all nodes in a cycle (no safe nodes)
   - Disconnected components with some containing cycles
   - Self-loops (node pointing to itself)

4. Optimization Techniques:
   - Using memoization to avoid redundant computations
   - Three-color marking for efficient cycle detection
   - Early termination once a cycle is detected
   - Reusing already computed safe node information

5. Real-world Applications:
   - Network routing (identifying stable paths)
   - Deadlock detection in systems
   - Process scheduling with dependencies
   - Dependency management in software builds

COMMON MISTAKES TO AVOID:
1. Incorrectly defining safe nodes (confusing with reachable nodes)
2. Not handling self-loops properly
3. Missing cycles in the graph
4. Inefficient cycle detection algorithms
5. Not returning the result in sorted order as required

RELATED PROBLEMS:
1. Course Schedule I & II (cycle detection in directed graphs)
2. Alien Dictionary (topological sort)
3. Redundant Connection (detecting and removing cycles)
4. Critical Connections in a Network (finding bridges)
5. Keys and Rooms (reachability in graphs)

REAL-WORLD APPLICATIONS:
1. Network Stability: Identifying stable network routes that won't lead to routing loops
2. Resource Allocation: Finding processes that can safely complete without deadlocks
3. Dependency Management: Identifying packages that can be safely updated
4. Circuit Design: Detecting feedback loops in electronic circuits
5. Traffic Management: Finding safe evacuation routes in emergency situations
*/
