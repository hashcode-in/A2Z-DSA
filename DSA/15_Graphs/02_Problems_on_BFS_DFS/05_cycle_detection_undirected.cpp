/*
PROBLEM: Cycle Detection in Undirected Graph
DIFFICULTY: Hard
COMPANIES: Amazon, Microsoft, Google, Facebook, LinkedIn
LEETCODE: Similar to https://leetcode.com/problems/course-schedule/ (but for undirected graphs)

PROBLEM STATEMENT:
Given an undirected graph represented as an adjacency list, determine if the graph contains a cycle.
A cycle is a path of length 3 or more that starts and ends at the same vertex.

Example:
Input: Graph with edges: 1-0-2-1 (forms a cycle 0-1-2-0)
Output: true (graph has a cycle)

Input: Graph with edges: 0-1, 1-2, 2-3 (no cycle)
Output: false (graph doesn't have a cycle)

APPROACH & INTUITION:
We can detect cycles in undirected graphs using either BFS or DFS:

1. DFS Approach:
   - Start a DFS from each unvisited vertex
   - Keep track of the parent vertex during DFS traversal
   - If we encounter an already visited vertex that is not the parent of the current vertex, a cycle exists

2. BFS Approach:
   - Start a BFS from each unvisited vertex
   - Keep track of the parent vertex during BFS traversal
   - If we encounter an already visited vertex that is not the parent of the current vertex, a cycle exists

TIME COMPLEXITY: O(V + E) where V = vertices, E = edges
SPACE COMPLEXITY: O(V) for the visited array and recursion stack/queue

SDE II INTERVIEW FOCUS:
- Difference between cycle detection in directed vs undirected graphs
- Different approaches (DFS, BFS, Union-Find)
- Edge cases (disconnected graph, self-loops, etc.)
- Applications of cycle detection in real-world problems

VARIATIONS:
1. Count the number of cycles in the graph
2. Find the shortest cycle in the graph
3. Determine if removing an edge breaks the cycle
4. Cycle detection in directed graphs
*/

#include <bits/stdc++.h>
using namespace std;

class CycleDetection {
public:
    // APPROACH 1: DFS (Recursive)
    static bool hasCycleDFS(vector<vector<int>>& adj) {
        int V = adj.size();
        vector<bool> visited(V, false);
        
        // Check for cycles in each connected component
        for (int i = 0; i < V; i++) {
            if (!visited[i]) {
                if (dfsUtil(adj, i, -1, visited)) {
                    return true;
                }
            }
        }
        
        return false;
    }
    
private:
    // DFS Utility function for cycle detection
    static bool dfsUtil(vector<vector<int>>& adj, int vertex, int parent, vector<bool>& visited) {
        visited[vertex] = true;
        
        // Visit all adjacent vertices
        for (int neighbor : adj[vertex]) {
            // If not visited, recursively check for cycle
            if (!visited[neighbor]) {
                if (dfsUtil(adj, neighbor, vertex, visited)) {
                    return true;
                }
            } 
            // If visited and not parent, cycle found
            else if (neighbor != parent) {
                return true;
            }
        }
        
        return false;
    }
    
public:
    // APPROACH 2: BFS (Iterative)
    static bool hasCycleBFS(vector<vector<int>>& adj) {
        int V = adj.size();
        vector<bool> visited(V, false);
        
        // Check for cycles in each connected component
        for (int i = 0; i < V; i++) {
            if (!visited[i]) {
                if (bfsUtil(adj, i, visited)) {
                    return true;
                }
            }
        }
        
        return false;
    }
    
private:
    // BFS Utility function for cycle detection
    static bool bfsUtil(vector<vector<int>>& adj, int start, vector<bool>& visited) {
        // Queue for BFS, storing {vertex, parent}
        queue<pair<int, int>> q;
        
        q.push({start, -1}); // Start vertex has no parent
        visited[start] = true;
        
        while (!q.empty()) {
            int vertex = q.front().first;
            int parent = q.front().second;
            q.pop();
            
            // Visit all adjacent vertices
            for (int neighbor : adj[vertex]) {
                // If not visited, add to queue
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push({neighbor, vertex});
                } 
                // If visited and not parent, cycle found
                else if (neighbor != parent) {
                    return true;
                }
            }
        }
        
        return false;
    }
    
public:
    // APPROACH 3: Union-Find (Disjoint Set)
    static bool hasCycleUnionFind(vector<pair<int, int>>& edges, int V) {
        // Initialize disjoint set
        vector<int> parent(V);
        vector<int> rank(V, 0);
        
        // Initialize each vertex as its own parent
        for (int i = 0; i < V; i++) {
            parent[i] = i;
        }
        
        // Process each edge
        for (const auto& edge : edges) {
            int u = edge.first;
            int v = edge.second;
            
            // Find parents of u and v
            int setU = findParent(parent, u);
            int setV = findParent(parent, v);
            
            // If both vertices already belong to same set, cycle exists
            if (setU == setV) {
                return true;
            }
            
            // Union the sets by rank
            unionSets(parent, rank, setU, setV);
        }
        
        return false;
    }
    
private:
    // Find operation with path compression
    static int findParent(vector<int>& parent, int vertex) {
        if (parent[vertex] == vertex) {
            return vertex;
        }
        
        // Path compression: make parent point directly to the root
        return parent[vertex] = findParent(parent, parent[vertex]);
    }
    
    // Union operation by rank
    static void unionSets(vector<int>& parent, vector<int>& rank, int x, int y) {
        // Attach smaller rank tree under root of higher rank tree
        if (rank[x] < rank[y]) {
            parent[x] = y;
        } else if (rank[x] > rank[y]) {
            parent[y] = x;
        } else {
            // If ranks are same, make one as root and increment its rank
            parent[y] = x;
            rank[x]++;
        }
    }
    
public:
    // APPROACH 4: Find All Cycles
    static vector<vector<int>> findAllCycles(vector<vector<int>>& adj) {
        int V = adj.size();
        vector<bool> visited(V, false);
        vector<int> parent(V, -1);
        vector<vector<int>> cycles;
        
        for (int i = 0; i < V; i++) {
            if (!visited[i]) {
                findCyclesDFS(adj, i, -1, visited, parent, cycles);
            }
        }
        
        return cycles;
    }
    
private:
    static void findCyclesDFS(vector<vector<int>>& adj, int vertex, int par, 
                             vector<bool>& visited, vector<int>& parent,
                             vector<vector<int>>& cycles) {
        visited[vertex] = true;
        parent[vertex] = par;
        
        for (int neighbor : adj[vertex]) {
            if (!visited[neighbor]) {
                findCyclesDFS(adj, neighbor, vertex, visited, parent, cycles);
            } 
            // Found a back edge (cycle)
            else if (neighbor != par && neighbor != -1) {
                // Reconstruct the cycle
                vector<int> cycle;
                int current = vertex;
                while (current != neighbor) {
                    cycle.push_back(current);
                    current = parent[current];
                }
                cycle.push_back(neighbor);
                cycle.push_back(vertex); // Complete the cycle
                
                // Add to list of cycles (if not already present)
                bool isDuplicate = false;
                for (const auto& existingCycle : cycles) {
                    if (cycle.size() == existingCycle.size()) {
                        set<int> cycleSet(cycle.begin(), cycle.end());
                        set<int> existingSet(existingCycle.begin(), existingCycle.end());
                        if (cycleSet == existingSet) {
                            isDuplicate = true;
                            break;
                        }
                    }
                }
                
                if (!isDuplicate) {
                    cycles.push_back(cycle);
                }
            }
        }
    }
    
public:
    // APPROACH 5: Find Shortest Cycle (Girth of the Graph)
    static int shortestCycle(vector<vector<int>>& adj) {
        int V = adj.size();
        int minCycleLen = INT_MAX;
        
        // Try BFS from each vertex
        for (int start = 0; start < V; start++) {
            // Distance array, initialized with infinity
            vector<int> dist(V, INT_MAX);
            vector<int> parent(V, -1);
            
            // Start BFS
            queue<int> q;
            q.push(start);
            dist[start] = 0;
            
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                
                // Check all neighbors
                for (int v : adj[u]) {
                    // If not visited
                    if (dist[v] == INT_MAX) {
                        dist[v] = dist[u] + 1;
                        parent[v] = u;
                        q.push(v);
                    }
                    // If visited and not parent, cycle found
                    else if (parent[u] != v) {
                        // Length of cycle = dist[u] + dist[v] + 1
                        minCycleLen = min(minCycleLen, dist[u] + dist[v] + 1);
                    }
                }
            }
        }
        
        return minCycleLen == INT_MAX ? -1 : minCycleLen;
    }
    
    // APPROACH 6: Check If Removing An Edge Breaks All Cycles
    static bool canRemoveEdgeToBreakCycle(vector<vector<int>>& adj, vector<pair<int, int>>& edges) {
        int V = adj.size();
        
        for (const auto& edge : edges) {
            int u = edge.first;
            int v = edge.second;
            
            // Remove the edge
            auto& adjU = adj[u];
            auto& adjV = adj[v];
            
            adjU.erase(remove(adjU.begin(), adjU.end(), v), adjU.end());
            adjV.erase(remove(adjV.begin(), adjV.end(), u), adjV.end());
            
            // Check if graph still has a cycle
            bool hasCycle = hasCycleDFS(adj);
            
            // Add the edge back
            adjU.push_back(v);
            adjV.push_back(u);
            
            // If no cycle after removal, this edge is critical
            if (!hasCycle) {
                return true;
            }
        }
        
        return false;
    }
};

// Utility class for creating and printing graphs
class GraphUtils {
public:
    // Create adjacency list from edge list
    static vector<vector<int>> createGraph(int V, vector<pair<int, int>>& edges) {
        vector<vector<int>> adj(V);
        
        for (const auto& edge : edges) {
            int u = edge.first;
            int v = edge.second;
            
            adj[u].push_back(v);
            adj[v].push_back(u); // Undirected graph
        }
        
        return adj;
    }
    
    // Print adjacency list
    static void printGraph(vector<vector<int>>& adj) {
        cout << "Graph Adjacency List:\n";
        for (int i = 0; i < adj.size(); i++) {
            cout << i << " -> ";
            for (int neighbor : adj[i]) {
                cout << neighbor << " ";
            }
            cout << "\n";
        }
    }
    
    // Print cycle
    static void printCycle(const vector<int>& cycle) {
        cout << "Cycle: ";
        for (int vertex : cycle) {
            cout << vertex << " ";
        }
        cout << "\n";
    }
};

// Test cases
int main() {
    cout << "=== CYCLE DETECTION IN UNDIRECTED GRAPH ===\n\n";
    
    // Test Case 1: Graph with a cycle
    cout << "Test Case 1: Graph with cycle\n";
    vector<pair<int, int>> edges1 = {{0, 1}, {1, 2}, {2, 0}};
    int V1 = 3;
    
    vector<vector<int>> adj1 = GraphUtils::createGraph(V1, edges1);
    GraphUtils::printGraph(adj1);
    
    cout << "DFS: Has Cycle? " << (CycleDetection::hasCycleDFS(adj1) ? "Yes" : "No") << "\n";
    cout << "BFS: Has Cycle? " << (CycleDetection::hasCycleBFS(adj1) ? "Yes" : "No") << "\n";
    cout << "Union-Find: Has Cycle? " << (CycleDetection::hasCycleUnionFind(edges1, V1) ? "Yes" : "No") << "\n";
    
    // Find all cycles
    vector<vector<int>> cycles1 = CycleDetection::findAllCycles(adj1);
    cout << "Number of cycles: " << cycles1.size() << "\n";
    for (const auto& cycle : cycles1) {
        GraphUtils::printCycle(cycle);
    }
    
    // Find shortest cycle
    int shortestCycle1 = CycleDetection::shortestCycle(adj1);
    cout << "Shortest cycle length: " << shortestCycle1 << "\n\n";
    
    // Test Case 2: Graph without a cycle
    cout << "Test Case 2: Graph without cycle\n";
    vector<pair<int, int>> edges2 = {{0, 1}, {1, 2}, {2, 3}};
    int V2 = 4;
    
    vector<vector<int>> adj2 = GraphUtils::createGraph(V2, edges2);
    GraphUtils::printGraph(adj2);
    
    cout << "DFS: Has Cycle? " << (CycleDetection::hasCycleDFS(adj2) ? "Yes" : "No") << "\n";
    cout << "BFS: Has Cycle? " << (CycleDetection::hasCycleBFS(adj2) ? "Yes" : "No") << "\n";
    cout << "Union-Find: Has Cycle? " << (CycleDetection::hasCycleUnionFind(edges2, V2) ? "Yes" : "No") << "\n\n";
    
    // Test Case 3: Graph with multiple cycles
    cout << "Test Case 3: Graph with multiple cycles\n";
    vector<pair<int, int>> edges3 = {{0, 1}, {1, 2}, {2, 0}, {2, 3}, {3, 4}, {4, 2}};
    int V3 = 5;
    
    vector<vector<int>> adj3 = GraphUtils::createGraph(V3, edges3);
    GraphUtils::printGraph(adj3);
    
    cout << "DFS: Has Cycle? " << (CycleDetection::hasCycleDFS(adj3) ? "Yes" : "No") << "\n";
    
    // Find all cycles
    vector<vector<int>> cycles3 = CycleDetection::findAllCycles(adj3);
    cout << "Number of cycles: " << cycles3.size() << "\n";
    for (const auto& cycle : cycles3) {
        GraphUtils::printCycle(cycle);
    }
    
    // Find shortest cycle
    int shortestCycle3 = CycleDetection::shortestCycle(adj3);
    cout << "Shortest cycle length: " << shortestCycle3 << "\n";
    
    // Check if removing an edge breaks all cycles
    cout << "Can break all cycles by removing an edge? " 
         << (CycleDetection::canRemoveEdgeToBreakCycle(adj3, edges3) ? "Yes" : "No") << "\n\n";
    
    // Test Case 4: Disconnected graph with cycles
    cout << "Test Case 4: Disconnected graph with cycles\n";
    vector<pair<int, int>> edges4 = {{0, 1}, {1, 2}, {2, 0}, {3, 4}, {4, 5}, {5, 3}};
    int V4 = 6;
    
    vector<vector<int>> adj4 = GraphUtils::createGraph(V4, edges4);
    GraphUtils::printGraph(adj4);
    
    cout << "DFS: Has Cycle? " << (CycleDetection::hasCycleDFS(adj4) ? "Yes" : "No") << "\n";
    cout << "BFS: Has Cycle? " << (CycleDetection::hasCycleBFS(adj4) ? "Yes" : "No") << "\n";
    
    // Find all cycles
    vector<vector<int>> cycles4 = CycleDetection::findAllCycles(adj4);
    cout << "Number of cycles: " << cycles4.size() << "\n";
    for (const auto& cycle : cycles4) {
        GraphUtils::printCycle(cycle);
    }
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Cycle Detection Approaches:
   - DFS: Intuitive approach, tracks parent vertices
   - BFS: Level-by-level exploration, also tracks parents
   - Union-Find: Efficient for edge-centric operations

2. Time and Space Complexity:
   - All approaches: O(V+E) time complexity
   - DFS: O(V) extra space for recursion stack
   - BFS: O(V) extra space for queue
   - Union-Find: O(V) extra space for disjoint sets

3. Handling Special Cases:
   - Disconnected graphs: Need to check all components
   - Self-loops: Immediate cycle detection
   - Multiple edges between same vertices: Consider using sets instead of lists

4. Applications of Cycle Detection:
   - Deadlock detection in operating systems
   - Dependency resolution in build systems
   - Circuit analysis in electrical engineering
   - Cycle detection in financial transactions

COMMON MISTAKES TO AVOID:
1. Not handling disconnected components
2. Confusing directed and undirected cycle detection logic
3. Not properly tracking parent vertices
4. Incorrect usage of visited array
5. Forgetting to reset visited array between searches

RELATED PROBLEMS:
1. Cycle Detection in Directed Graphs
2. Course Schedule I & II (Topological Sort)
3. Redundant Connection
4. Critical Connections in a Network
5. Minimum Spanning Tree

REAL-WORLD APPLICATIONS:
1. Deadlock Detection: Cycles in resource allocation graphs indicate deadlocks
2. Circuit Analysis: Cycles in electrical circuits determine current flow patterns
3. Dependency Management: Cycles in dependency graphs indicate circular dependencies
4. Social Network Analysis: Cycles indicate close-knit communities
5. Financial Fraud Detection: Cycles in transaction graphs may indicate money laundering
*/
