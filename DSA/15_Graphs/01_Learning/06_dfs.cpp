/*
PROBLEM: DFS (Depth-First Search)
DIFFICULTY: Hard
COMPANIES: Google, Amazon, Microsoft, Facebook, Apple, Netflix, Uber
LEETCODE: N/A (Fundamental Algorithm)

PROBLEM STATEMENT:
Implement Depth-First Search (DFS) traversal for graphs.
DFS explores as far as possible along each branch before backtracking.
It can be implemented using recursion (implicit stack) or explicit stack.

Key Applications:
1. Topological sorting
2. Cycle detection
3. Connected components
4. Path finding
5. Maze solving
6. Strongly connected components

APPROACH & INTUITION:
DFS uses a stack (implicit via recursion or explicit):
1. Start from a source node, mark it visited
2. Recursively visit all unvisited neighbors
3. Backtrack when no more unvisited neighbors exist

Recursive: Uses function call stack
Iterative: Uses explicit stack data structure

TIME COMPLEXITY: O(V + E) where V = vertices, E = edges
SPACE COMPLEXITY: O(V) for visited array + O(V) for recursion stack

SDE II INTERVIEW FOCUS:
- Recursive vs Iterative implementation
- When to use DFS over BFS
- Applications in cycle detection and topological sorting
- Handling disconnected graphs
- Path reconstruction and backtracking

VARIATIONS:
1. Recursive DFS
2. Iterative DFS
3. DFS with path tracking
4. DFS for cycle detection
5. DFS for topological sorting
6. DFS for strongly connected components
*/

#include <bits/stdc++.h>
using namespace std;

class DFS {
public:
    // 1. RECURSIVE DFS IMPLEMENTATION
    // Standard recursive DFS traversal
    static void dfsRecursiveUtil(vector<vector<int>>& adj, int node, 
                                vector<bool>& visited, vector<int>& result) {
        visited[node] = true;
        result.push_back(node);
        
        // Visit all unvisited neighbors
        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                dfsRecursiveUtil(adj, neighbor, visited, result);
            }
        }
    }
    
    static vector<int> dfsRecursive(vector<vector<int>>& adj, int start) {
        int n = adj.size();
        vector<bool> visited(n, false);
        vector<int> result;
        
        dfsRecursiveUtil(adj, start, visited, result);
        return result;
    }
    
    // 2. ITERATIVE DFS IMPLEMENTATION
    // DFS using explicit stack
    static vector<int> dfsIterative(vector<vector<int>>& adj, int start) {
        int n = adj.size();
        vector<bool> visited(n, false);
        vector<int> result;
        stack<int> st;
        
        st.push(start);
        
        while (!st.empty()) {
            int node = st.top();
            st.pop();
            
            if (!visited[node]) {
                visited[node] = true;
                result.push_back(node);
                
                // Add neighbors to stack (in reverse order for consistent traversal)
                for (int i = adj[node].size() - 1; i >= 0; i--) {
                    int neighbor = adj[node][i];
                    if (!visited[neighbor]) {
                        st.push(neighbor);
                    }
                }
            }
        }
        
        return result;
    }
    
    // 3. DFS FOR DISCONNECTED GRAPHS
    // Handle graphs with multiple connected components
    static vector<int> dfsComplete(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<bool> visited(n, false);
        vector<int> result;
        
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                dfsRecursiveUtil(adj, i, visited, result);
            }
        }
        
        return result;
    }
    
    // 4. DFS WITH PATH TRACKING
    // Find path between two nodes
    static bool dfsPathUtil(vector<vector<int>>& adj, int current, int target,
                           vector<bool>& visited, vector<int>& path) {
        visited[current] = true;
        path.push_back(current);
        
        if (current == target) {
            return true; // Path found
        }
        
        for (int neighbor : adj[current]) {
            if (!visited[neighbor]) {
                if (dfsPathUtil(adj, neighbor, target, visited, path)) {
                    return true;
                }
            }
        }
        
        path.pop_back(); // Backtrack
        return false;
    }
    
    static vector<int> findPath(vector<vector<int>>& adj, int start, int end) {
        int n = adj.size();
        vector<bool> visited(n, false);
        vector<int> path;
        
        if (dfsPathUtil(adj, start, end, visited, path)) {
            return path;
        }
        return {}; // No path found
    }
    
    // 5. DFS FOR CYCLE DETECTION IN UNDIRECTED GRAPH
    static bool dfsHasCycleUtil(vector<vector<int>>& adj, int node, int parent,
                               vector<bool>& visited) {
        visited[node] = true;
        
        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                if (dfsHasCycleUtil(adj, neighbor, node, visited)) {
                    return true;
                }
            } else if (neighbor != parent) {
                return true; // Back edge found (cycle)
            }
        }
        
        return false;
    }
    
    static bool hasCycleUndirected(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<bool> visited(n, false);
        
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                if (dfsHasCycleUtil(adj, i, -1, visited)) {
                    return true;
                }
            }
        }
        
        return false;
    }
    
    // 6. DFS FOR CYCLE DETECTION IN DIRECTED GRAPH
    static bool dfsHasCycleDirectedUtil(vector<vector<int>>& adj, int node,
                                       vector<int>& color) {
        color[node] = 1; // Gray (currently being processed)
        
        for (int neighbor : adj[node]) {
            if (color[neighbor] == 1) {
                return true; // Back edge to gray node (cycle)
            }
            if (color[neighbor] == 0 && dfsHasCycleDirectedUtil(adj, neighbor, color)) {
                return true;
            }
        }
        
        color[node] = 2; // Black (completely processed)
        return false;
    }
    
    static bool hasCycleDirected(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<int> color(n, 0); // 0: White, 1: Gray, 2: Black
        
        for (int i = 0; i < n; i++) {
            if (color[i] == 0) {
                if (dfsHasCycleDirectedUtil(adj, i, color)) {
                    return true;
                }
            }
        }
        
        return false;
    }
    
    // 7. TOPOLOGICAL SORT USING DFS
    static void topologicalSortUtil(vector<vector<int>>& adj, int node,
                                   vector<bool>& visited, stack<int>& topoStack) {
        visited[node] = true;
        
        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                topologicalSortUtil(adj, neighbor, visited, topoStack);
            }
        }
        
        topoStack.push(node); // Add to stack after processing all neighbors
    }
    
    static vector<int> topologicalSort(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<bool> visited(n, false);
        stack<int> topoStack;
        
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                topologicalSortUtil(adj, i, visited, topoStack);
            }
        }
        
        vector<int> result;
        while (!topoStack.empty()) {
            result.push_back(topoStack.top());
            topoStack.pop();
        }
        
        return result;
    }
    
    // 8. CONNECTED COMPONENTS COUNT
    static int countConnectedComponents(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<bool> visited(n, false);
        int components = 0;
        
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                components++;
                vector<int> temp;
                dfsRecursiveUtil(adj, i, visited, temp);
            }
        }
        
        return components;
    }
    
    // 9. DFS FOR STRONGLY CONNECTED COMPONENTS (Kosaraju's Algorithm)
    static void dfsForSCC1(vector<vector<int>>& adj, int node,
                          vector<bool>& visited, stack<int>& finishStack) {
        visited[node] = true;
        
        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                dfsForSCC1(adj, neighbor, visited, finishStack);
            }
        }
        
        finishStack.push(node);
    }
    
    static void dfsForSCC2(vector<vector<int>>& adj, int node,
                          vector<bool>& visited, vector<int>& component) {
        visited[node] = true;
        component.push_back(node);
        
        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                dfsForSCC2(adj, neighbor, visited, component);
            }
        }
    }
    
    static vector<vector<int>> stronglyConnectedComponents(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<bool> visited(n, false);
        stack<int> finishStack;
        
        // Step 1: Fill vertices in stack according to their finishing times
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                dfsForSCC1(adj, i, visited, finishStack);
            }
        }
        
        // Step 2: Create transpose graph
        vector<vector<int>> transpose(n);
        for (int i = 0; i < n; i++) {
            for (int neighbor : adj[i]) {
                transpose[neighbor].push_back(i);
            }
        }
        
        // Step 3: Process vertices in order of decreasing finish time
        fill(visited.begin(), visited.end(), false);
        vector<vector<int>> sccs;
        
        while (!finishStack.empty()) {
            int node = finishStack.top();
            finishStack.pop();
            
            if (!visited[node]) {
                vector<int> component;
                dfsForSCC2(transpose, node, visited, component);
                sccs.push_back(component);
            }
        }
        
        return sccs;
    }
    
    // 10. DFS FOR BIPARTITE GRAPH CHECKING
    static bool dfsIsBipartiteUtil(vector<vector<int>>& adj, int node,
                                  vector<int>& color, int currentColor) {
        color[node] = currentColor;
        
        for (int neighbor : adj[node]) {
            if (color[neighbor] == -1) {
                if (!dfsIsBipartiteUtil(adj, neighbor, color, 1 - currentColor)) {
                    return false;
                }
            } else if (color[neighbor] == currentColor) {
                return false; // Same color as current node
            }
        }
        
        return true;
    }
    
    static bool isBipartite(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<int> color(n, -1);
        
        for (int i = 0; i < n; i++) {
            if (color[i] == -1) {
                if (!dfsIsBipartiteUtil(adj, i, color, 0)) {
                    return false;
                }
            }
        }
        
        return true;
    }
};

// Utility class for graph creation and testing
class GraphUtils {
public:
    static vector<vector<int>> createAdjList(int n, vector<pair<int, int>>& edges, bool directed = false) {
        vector<vector<int>> adj(n);
        for (auto [u, v] : edges) {
            adj[u].push_back(v);
            if (!directed) {
                adj[v].push_back(u);
            }
        }
        return adj;
    }
    
    static void printTraversal(const vector<int>& traversal, const string& title) {
        cout << title << ": ";
        for (int node : traversal) {
            cout << node << " ";
        }
        cout << "\n";
    }
    
    static void printSCCs(const vector<vector<int>>& sccs) {
        cout << "Strongly Connected Components:\n";
        for (int i = 0; i < sccs.size(); i++) {
            cout << "SCC " << i + 1 << ": ";
            for (int node : sccs[i]) {
                cout << node << " ";
            }
            cout << "\n";
        }
    }
};

// Comprehensive test cases and demonstrations
int main() {
    cout << "=== DFS ALGORITHM DEMONSTRATIONS ===\n\n";
    
    // Test Graph:
    //     0
    //   /   \
    //  1     2
    //  |     |
    //  3     4
    //   \   /
    //     5
    
    vector<pair<int, int>> edges = {{0,1}, {0,2}, {1,3}, {2,4}, {3,5}, {4,5}};
    vector<vector<int>> adj = GraphUtils::createAdjList(6, edges);
    
    // 1. Recursive DFS
    cout << "1. RECURSIVE DFS TRAVERSAL:\n";
    vector<int> dfsRecResult = DFS::dfsRecursive(adj, 0);
    GraphUtils::printTraversal(dfsRecResult, "DFS Recursive from node 0");
    cout << "\n";
    
    // 2. Iterative DFS
    cout << "2. ITERATIVE DFS TRAVERSAL:\n";
    vector<int> dfsIterResult = DFS::dfsIterative(adj, 0);
    GraphUtils::printTraversal(dfsIterResult, "DFS Iterative from node 0");
    cout << "\n";
    
    // 3. Path Finding
    cout << "3. PATH FINDING:\n";
    vector<int> path = DFS::findPath(adj, 0, 5);
    cout << "Path from 0 to 5: ";
    for (int node : path) {
        cout << node << " ";
    }
    cout << "\n\n";
    
    // 4. Cycle Detection (Undirected)
    cout << "4. CYCLE DETECTION (UNDIRECTED):\n";
    bool hasCycle = DFS::hasCycleUndirected(adj);
    cout << "Does undirected graph have cycle? " << (hasCycle ? "Yes" : "No") << "\n\n";
    
    // 5. Connected Components
    cout << "5. CONNECTED COMPONENTS:\n";
    int components = DFS::countConnectedComponents(adj);
    cout << "Number of connected components: " << components << "\n\n";
    
    // 6. Directed Graph Tests
    cout << "6. DIRECTED GRAPH TESTS:\n";
    vector<pair<int, int>> directedEdges = {{0,1}, {1,2}, {2,3}, {3,1}}; // Has cycle
    vector<vector<int>> directedAdj = GraphUtils::createAdjList(4, directedEdges, true);
    
    bool directedCycle = DFS::hasCycleDirected(directedAdj);
    cout << "Does directed graph have cycle? " << (directedCycle ? "Yes" : "No") << "\n";
    
    // 7. Topological Sort (DAG)
    cout << "\n7. TOPOLOGICAL SORT:\n";
    vector<pair<int, int>> dagEdges = {{5,2}, {5,0}, {4,0}, {4,1}, {2,3}, {3,1}};
    vector<vector<int>> dagAdj = GraphUtils::createAdjList(6, dagEdges, true);
    
    vector<int> topoSort = DFS::topologicalSort(dagAdj);
    GraphUtils::printTraversal(topoSort, "Topological Sort");
    cout << "\n";
    
    // 8. Strongly Connected Components
    cout << "8. STRONGLY CONNECTED COMPONENTS:\n";
    vector<pair<int, int>> sccEdges = {{1,0}, {0,2}, {2,1}, {0,3}, {3,4}};
    vector<vector<int>> sccAdj = GraphUtils::createAdjList(5, sccEdges, true);
    
    vector<vector<int>> sccs = DFS::stronglyConnectedComponents(sccAdj);
    GraphUtils::printSCCs(sccs);
    cout << "\n";
    
    // 9. Bipartite Check
    cout << "9. BIPARTITE GRAPH CHECK:\n";
    bool bipartite = DFS::isBipartite(adj);
    cout << "Is graph bipartite? " << (bipartite ? "Yes" : "No") << "\n";
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. DFS vs BFS Comparison:
   - DFS: Goes deep first, uses less memory, good for path finding
   - BFS: Level-by-level, finds shortest path, uses more memory
   
2. Recursive vs Iterative DFS:
   - Recursive: Cleaner code, uses implicit stack, risk of stack overflow
   - Iterative: More control, explicit stack, handles deep graphs better
   
3. When to use DFS:
   - Topological sorting
   - Cycle detection
   - Path finding with backtracking
   - Strongly connected components
   - Maze solving

4. Time and Space Complexity:
   - Time: O(V + E) for adjacency list
   - Space: O(V) for visited array + O(V) for recursion stack
   - Iterative version uses O(V) for explicit stack

COMMON MISTAKES TO AVOID:
1. Stack overflow in recursive implementation for large graphs
2. Not handling disconnected graphs
3. Incorrect cycle detection logic
4. Forgetting to mark nodes as visited
5. Not considering the order of neighbor traversal

RELATED PROBLEMS:
1. Number of Islands (DFS on grid)
2. Course Schedule (Cycle detection + Topological sort)
3. Clone Graph (DFS with node creation)
4. Path Sum in Binary Tree
5. Surrounded Regions (DFS flood fill)

REAL-WORLD APPLICATIONS:
1. Maze Solving (path finding with backtracking)
2. Dependency Resolution (topological sorting)
3. Deadlock Detection (cycle detection)
4. Web Crawling (depth-first exploration)
5. Compiler Design (syntax tree traversal)
6. Social Network Analysis (finding communities)
*/
