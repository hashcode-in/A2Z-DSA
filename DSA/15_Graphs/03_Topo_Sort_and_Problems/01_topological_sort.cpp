/*
PROBLEM: Topological Sort
DIFFICULTY: Hard
COMPANIES: Amazon, Google, Microsoft, Facebook, LinkedIn
LEETCODE: https://leetcode.com/problems/course-schedule-ii/ (similar concept)

PROBLEM STATEMENT:
Topological sorting for a Directed Acyclic Graph (DAG) is a linear ordering of vertices such that 
for every directed edge u->v, vertex u comes before v in the ordering. 
Topological sorting is only possible for Directed Acyclic Graphs (DAGs).

Example:
Input: Adjacency List of a DAG
[[1, 2], [3], [3], []]
(0 -> 1, 0 -> 2, 1 -> 3, 2 -> 3)

Output: [0, 1, 2, 3] or [0, 2, 1, 3]
Both are valid topological sorts as they maintain the ordering constraint.

APPROACH & INTUITION:
There are two main algorithms for topological sorting:
1. DFS-based algorithm: 
   - Perform DFS on the graph
   - After exploring all neighbors of a vertex, add it to the front of the result list
   - This ensures that vertices with no outgoing edges appear first in the reversed order

2. Kahn's Algorithm (BFS-based):
   - Calculate in-degree for each vertex
   - Start with vertices having 0 in-degree
   - Remove these vertices and their edges, update in-degrees
   - Repeat until all vertices are processed

TIME COMPLEXITY: O(V + E) where V is the number of vertices and E is the number of edges
SPACE COMPLEXITY: O(V) for the visited array and result list

SDE II INTERVIEW FOCUS:
- Understanding that topological sort only works for DAGs
- Detecting cycles in a directed graph
- Implementing both DFS and BFS approaches
- Understanding the applications of topological sort

VARIATIONS:
1. Detect if a graph has a valid topological sort (check for cycles)
2. Find all possible topological orderings
3. Find the lexicographically smallest topological ordering
*/

#include <bits/stdc++.h>
using namespace std;

class TopologicalSort {
public:
    // APPROACH 1: DFS-based topological sort
    static vector<int> topoSortDFS(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<bool> visited(n, false);
        stack<int> stack;
        
        // Perform DFS for each unvisited vertex
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                dfsUtil(adj, i, visited, stack);
            }
        }
        
        // Convert stack to vector
        vector<int> result;
        while (!stack.empty()) {
            result.push_back(stack.top());
            stack.pop();
        }
        
        return result;
    }
    
private:
    // DFS utility function for topological sort
    static void dfsUtil(vector<vector<int>>& adj, int node, vector<bool>& visited, stack<int>& stack) {
        // Mark current node as visited
        visited[node] = true;
        
        // Recursively process all adjacent vertices
        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                dfsUtil(adj, neighbor, visited, stack);
            }
        }
        
        // After processing all neighbors, push current vertex to stack
        stack.push(node);
    }
    
public:
    // APPROACH 2: Kahn's Algorithm (BFS-based topological sort)
    static vector<int> topoSortBFS(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<int> inDegree(n, 0);
        
        // Calculate in-degree for each vertex
        for (int i = 0; i < n; i++) {
            for (int neighbor : adj[i]) {
                inDegree[neighbor]++;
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
        vector<int> result;
        while (!q.empty()) {
            int node = q.front();
            q.pop();
            result.push_back(node);
            
            // Reduce in-degree of neighbors
            for (int neighbor : adj[node]) {
                inDegree[neighbor]--;
                if (inDegree[neighbor] == 0) {
                    q.push(neighbor);
                }
            }
        }
        
        // If topological sort is not possible (graph has cycles)
        if (result.size() != n) {
            return {}; // Return empty vector to indicate cycle
        }
        
        return result;
    }
    
    // VARIATION 1: Check if graph has a valid topological sort (no cycles)
    static bool hasValidTopoSort(vector<vector<int>>& adj) {
        vector<int> topo = topoSortBFS(adj);
        return topo.size() == adj.size(); // If result size equals number of nodes, valid topo exists
    }
    
    // VARIATION 2: Find all possible topological orderings
    static void findAllTopoSorts(vector<vector<int>>& adj, vector<vector<int>>& result) {
        int n = adj.size();
        vector<int> inDegree(n, 0);
        
        // Calculate in-degree for each vertex
        for (int i = 0; i < n; i++) {
            for (int neighbor : adj[i]) {
                inDegree[neighbor]++;
            }
        }
        
        vector<bool> visited(n, false);
        vector<int> currentOrder;
        
        // DFS to find all topological orderings
        allTopoSortsDFS(adj, inDegree, visited, currentOrder, result);
    }
    
private:
    // DFS utility for finding all topological orders
    static void allTopoSortsDFS(vector<vector<int>>& adj, vector<int>& inDegree, 
                               vector<bool>& visited, vector<int>& currentOrder, 
                               vector<vector<int>>& result) {
        int n = adj.size();
        bool flag = false;
        
        // Process all vertices with 0 in-degree
        for (int i = 0; i < n; i++) {
            if (inDegree[i] == 0 && !visited[i]) {
                // Reduce in-degree of all neighbors
                for (int neighbor : adj[i]) {
                    inDegree[neighbor]--;
                }
                
                // Add to current ordering
                currentOrder.push_back(i);
                visited[i] = true;
                
                // Recur to find all orderings
                allTopoSortsDFS(adj, inDegree, visited, currentOrder, result);
                
                // Backtrack
                visited[i] = false;
                currentOrder.pop_back();
                for (int neighbor : adj[i]) {
                    inDegree[neighbor]++;
                }
                
                flag = true;
            }
        }
        
        // If all vertices are included, add the current ordering to result
        if (!flag && currentOrder.size() == n) {
            result.push_back(currentOrder);
        }
    }
    
public:
    // VARIATION 3: Find lexicographically smallest topological ordering
    static vector<int> lexicographicallySmallestTopoSort(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<int> inDegree(n, 0);
        
        // Calculate in-degree for each vertex
        for (int i = 0; i < n; i++) {
            for (int neighbor : adj[i]) {
                inDegree[neighbor]++;
            }
        }
        
        // Use priority queue (min-heap) to always get smallest vertex with 0 in-degree
        priority_queue<int, vector<int>, greater<int>> pq;
        for (int i = 0; i < n; i++) {
            if (inDegree[i] == 0) {
                pq.push(i);
            }
        }
        
        vector<int> result;
        while (!pq.empty()) {
            int node = pq.top();
            pq.pop();
            result.push_back(node);
            
            for (int neighbor : adj[node]) {
                inDegree[neighbor]--;
                if (inDegree[neighbor] == 0) {
                    pq.push(neighbor);
                }
            }
        }
        
        if (result.size() != n) {
            return {}; // Return empty vector to indicate cycle
        }
        
        return result;
    }
    
    // BONUS: Topological sort with detecting cycles using colors
    static vector<int> topoSortWithCycleDetection(vector<vector<int>>& adj) {
        int n = adj.size();
        // 0: unvisited, 1: in processing, 2: processed
        vector<int> colors(n, 0);
        stack<int> stack;
        
        for (int i = 0; i < n; i++) {
            if (colors[i] == 0) {
                if (dfsWithCycleDetection(adj, i, colors, stack)) {
                    return {}; // Cycle detected
                }
            }
        }
        
        vector<int> result;
        while (!stack.empty()) {
            result.push_back(stack.top());
            stack.pop();
        }
        
        return result;
    }
    
private:
    // DFS with cycle detection using colors
    static bool dfsWithCycleDetection(vector<vector<int>>& adj, int node, vector<int>& colors, stack<int>& stack) {
        // Mark as in processing
        colors[node] = 1;
        
        for (int neighbor : adj[node]) {
            if (colors[neighbor] == 0) {
                if (dfsWithCycleDetection(adj, neighbor, colors, stack)) {
                    return true; // Cycle detected
                }
            } else if (colors[neighbor] == 1) {
                return true; // Back edge found, cycle detected
            }
        }
        
        // Mark as processed
        colors[node] = 2;
        stack.push(node);
        
        return false; // No cycle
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
    
    // Print a topological order
    static void printTopoOrder(const vector<int>& order) {
        if (order.empty()) {
            cout << "No valid topological ordering (graph has cycles)" << endl;
            return;
        }
        
        cout << "Topological Order: ";
        for (int node : order) {
            cout << node << " ";
        }
        cout << endl;
    }
};

// Test cases
int main() {
    cout << "=== TOPOLOGICAL SORT ===\n\n";
    
    // Test Case 1: Simple DAG
    cout << "Test Case 1: Simple DAG\n";
    vector<vector<int>> edges1 = {{0, 1}, {0, 2}, {1, 3}, {2, 3}};
    vector<vector<int>> adj1 = GraphUtils::createAdjList(4, edges1);
    
    GraphUtils::printAdjList(adj1);
    
    // DFS-based topological sort
    vector<int> topo1_dfs = TopologicalSort::topoSortDFS(adj1);
    cout << "DFS-based Topological Sort:" << endl;
    GraphUtils::printTopoOrder(topo1_dfs);
    
    // Kahn's Algorithm (BFS-based)
    vector<int> topo1_bfs = TopologicalSort::topoSortBFS(adj1);
    cout << "Kahn's Algorithm (BFS-based):" << endl;
    GraphUtils::printTopoOrder(topo1_bfs);
    
    // Lexicographically smallest topological ordering
    vector<int> topo1_lex = TopologicalSort::lexicographicallySmallestTopoSort(adj1);
    cout << "Lexicographically Smallest Topological Sort:" << endl;
    GraphUtils::printTopoOrder(topo1_lex);
    
    // Test Case 2: Graph with a cycle
    cout << "\nTest Case 2: Graph with a Cycle\n";
    vector<vector<int>> edges2 = {{0, 1}, {1, 2}, {2, 0}};
    vector<vector<int>> adj2 = GraphUtils::createAdjList(3, edges2);
    
    GraphUtils::printAdjList(adj2);
    
    // Check if a valid topological sort exists
    bool valid2 = TopologicalSort::hasValidTopoSort(adj2);
    cout << "Has Valid Topological Sort: " << (valid2 ? "Yes" : "No") << endl;
    
    // Try to get topological sort with cycle detection
    vector<int> topo2_cycle = TopologicalSort::topoSortWithCycleDetection(adj2);
    cout << "Topological Sort with Cycle Detection:" << endl;
    GraphUtils::printTopoOrder(topo2_cycle);
    
    // Test Case 3: Complex DAG
    cout << "\nTest Case 3: Complex DAG\n";
    vector<vector<int>> edges3 = {
        {0, 1}, {0, 2}, {0, 3},
        {1, 4}, {2, 4}, {2, 5},
        {3, 5}, {4, 6}, {5, 6}
    };
    vector<vector<int>> adj3 = GraphUtils::createAdjList(7, edges3);
    
    GraphUtils::printAdjList(adj3);
    
    // DFS-based topological sort
    vector<int> topo3_dfs = TopologicalSort::topoSortDFS(adj3);
    cout << "DFS-based Topological Sort:" << endl;
    GraphUtils::printTopoOrder(topo3_dfs);
    
    // All possible topological orderings (limited output for large graphs)
    cout << "All Possible Topological Orderings:" << endl;
    vector<vector<int>> all_topo;
    TopologicalSort::findAllTopoSorts(adj3, all_topo);
    
    int count = 0;
    for (const auto& order : all_topo) {
        if (count < 5) { // Limit output to first 5 orderings
            GraphUtils::printTopoOrder(order);
        }
        count++;
    }
    cout << "Total number of valid topological orderings: " << all_topo.size() << endl;
    
    // Test Case 4: Single node
    cout << "\nTest Case 4: Single Node\n";
    vector<vector<int>> adj4 = {{}};
    
    // DFS-based topological sort
    vector<int> topo4_dfs = TopologicalSort::topoSortDFS(adj4);
    cout << "Topological Sort: ";
    GraphUtils::printTopoOrder(topo4_dfs);
    
    // Test Case 5: Empty graph
    cout << "\nTest Case 5: Empty Graph\n";
    vector<vector<int>> adj5;
    
    // Kahn's Algorithm (BFS-based)
    vector<int> topo5_bfs = TopologicalSort::topoSortBFS(adj5);
    cout << "Topological Sort: ";
    GraphUtils::printTopoOrder(topo5_bfs);
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Topological Sort Definition:
   - A linear ordering of vertices such that for every directed edge u->v, vertex u comes before v in the ordering
   - Only possible for Directed Acyclic Graphs (DAGs)

2. Applications:
   - Scheduling tasks with dependencies
   - Build systems (compilation ordering)
   - Course prerequisites planning
   - Symbolic formula evaluation
   - Circuit evaluation in electronics

3. DFS vs. BFS Approach:
   - DFS: More intuitive for recursive implementation
   - Kahn's (BFS): Easier to detect cycles and find lexicographically smallest ordering
   - Both have the same time complexity: O(V + E)

4. Cycle Detection:
   - A graph with a cycle cannot have a valid topological sort
   - Kahn's algorithm naturally detects cycles (if result size != node count)
   - DFS can detect cycles using color marking or checking for back edges

5. Special Cases and Edge Cases:
   - Empty graph: Returns empty list
   - Single node graph: Returns just that node
   - Multiple valid orderings may exist for the same graph

COMMON MISTAKES TO AVOID:
1. Not checking if the graph is a DAG before attempting topological sort
2. Incorrectly implementing the DFS-based approach (not using a stack)
3. Forgetting to handle disconnected components
4. Confusing the order of vertices (in DFS approach, remember to reverse the stack)
5. Incorrect cycle detection logic

RELATED PROBLEMS:
1. Course Schedule I & II
2. Alien Dictionary
3. Minimum Height Trees
4. Parallel Courses
5. Sequence Reconstruction

REAL-WORLD APPLICATIONS:
1. Dependency Resolution: Package managers use topo sort to resolve dependencies
2. Task Scheduling: Project management systems use it for task scheduling
3. Build Systems: Compilers use it to determine compilation order
4. Instruction Scheduling: Processor instruction scheduling
5. Data Serialization: Ordering objects for serialization
*/
