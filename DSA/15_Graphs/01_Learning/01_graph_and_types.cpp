/*
PROBLEM: Graph and Types
DIFFICULTY: Easy
COMPANIES: Google, Amazon, Microsoft, Facebook, Apple
LEETCODE: N/A (Conceptual)

PROBLEM STATEMENT:
Understanding different types of graphs and their properties:
1. Directed vs Undirected Graphs
2. Weighted vs Unweighted Graphs
3. Cyclic vs Acyclic Graphs
4. Connected vs Disconnected Graphs
5. Simple vs Multi Graphs
6. Complete Graphs, Trees, DAGs

APPROACH & INTUITION:
This is a conceptual problem focusing on graph theory fundamentals.
We'll implement examples of different graph types and their characteristics.

TIME COMPLEXITY: O(1) for definitions, O(V+E) for traversals
SPACE COMPLEXITY: O(V+E) for storage

SDE II INTERVIEW FOCUS:
- Explain different graph types with examples
- Discuss when to use each representation
- Memory and time trade-offs
- Real-world applications of each type

VARIATIONS:
1. Identify graph type from given properties
2. Convert between different representations
3. Optimize for specific operations
*/

#include <bits/stdc++.h>
using namespace std;

class GraphTypes {
public:
    // 1. UNDIRECTED GRAPH
    // Edges have no direction, if (u,v) exists then (v,u) also exists
    class UndirectedGraph {
    private:
        int vertices;
        vector<vector<int>> adjList;
        
    public:
        UndirectedGraph(int v) : vertices(v), adjList(v) {}
        
        void addEdge(int u, int v) {
            adjList[u].push_back(v);
            adjList[v].push_back(u); // Both directions
        }
        
        void display() {
            cout << "Undirected Graph:\n";
            for (int i = 0; i < vertices; i++) {
                cout << i << " -> ";
                for (int neighbor : adjList[i]) {
                    cout << neighbor << " ";
                }
                cout << "\n";
            }
        }
    };
    
    // 2. DIRECTED GRAPH (DIGRAPH)
    // Edges have direction, (u,v) doesn't imply (v,u)
    class DirectedGraph {
    private:
        int vertices;
        vector<vector<int>> adjList;
        
    public:
        DirectedGraph(int v) : vertices(v), adjList(v) {}
        
        void addEdge(int u, int v) {
            adjList[u].push_back(v); // Only one direction
        }
        
        void display() {
            cout << "Directed Graph:\n";
            for (int i = 0; i < vertices; i++) {
                cout << i << " -> ";
                for (int neighbor : adjList[i]) {
                    cout << neighbor << " ";
                }
                cout << "\n";
            }
        }
    };
    
    // 3. WEIGHTED GRAPH
    // Edges have weights/costs associated with them
    class WeightedGraph {
    private:
        int vertices;
        vector<vector<pair<int, int>>> adjList; // {neighbor, weight}
        
    public:
        WeightedGraph(int v) : vertices(v), adjList(v) {}
        
        void addEdge(int u, int v, int weight) {
            adjList[u].push_back({v, weight});
            adjList[v].push_back({u, weight}); // Undirected weighted
        }
        
        void display() {
            cout << "Weighted Graph:\n";
            for (int i = 0; i < vertices; i++) {
                cout << i << " -> ";
                for (auto& edge : adjList[i]) {
                    cout << "(" << edge.first << "," << edge.second << ") ";
                }
                cout << "\n";
            }
        }
    };
    
    // 4. GRAPH PROPERTIES CHECKER
    class GraphProperties {
    private:
        vector<vector<int>> adj;
        int vertices;
        
    public:
        GraphProperties(int v) : vertices(v), adj(v) {}
        
        void addEdge(int u, int v) {
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        
        // Check if graph is connected
        bool isConnected() {
            vector<bool> visited(vertices, false);
            dfs(0, visited);
            
            for (bool v : visited) {
                if (!v) return false;
            }
            return true;
        }
        
        // Check if graph has cycle
        bool hasCycle() {
            vector<bool> visited(vertices, false);
            
            for (int i = 0; i < vertices; i++) {
                if (!visited[i]) {
                    if (dfsHasCycle(i, -1, visited)) {
                        return true;
                    }
                }
            }
            return false;
        }
        
        // Check if graph is bipartite
        bool isBipartite() {
            vector<int> color(vertices, -1);
            
            for (int i = 0; i < vertices; i++) {
                if (color[i] == -1) {
                    if (!bfsColorCheck(i, color)) {
                        return false;
                    }
                }
            }
            return true;
        }
        
    private:
        void dfs(int node, vector<bool>& visited) {
            visited[node] = true;
            for (int neighbor : adj[node]) {
                if (!visited[neighbor]) {
                    dfs(neighbor, visited);
                }
            }
        }
        
        bool dfsHasCycle(int node, int parent, vector<bool>& visited) {
            visited[node] = true;
            
            for (int neighbor : adj[node]) {
                if (!visited[neighbor]) {
                    if (dfsHasCycle(neighbor, node, visited)) {
                        return true;
                    }
                } else if (neighbor != parent) {
                    return true;
                }
            }
            return false;
        }
        
        bool bfsColorCheck(int start, vector<int>& color) {
            queue<int> q;
            q.push(start);
            color[start] = 0;
            
            while (!q.empty()) {
                int node = q.front();
                q.pop();
                
                for (int neighbor : adj[node]) {
                    if (color[neighbor] == -1) {
                        color[neighbor] = 1 - color[node];
                        q.push(neighbor);
                    } else if (color[neighbor] == color[node]) {
                        return false;
                    }
                }
            }
            return true;
        }
    };
};

// Demonstration and test cases
int main() {
    cout << "=== GRAPH TYPES DEMONSTRATION ===\n\n";
    
    // 1. Undirected Graph Example
    cout << "1. UNDIRECTED GRAPH:\n";
    GraphTypes::UndirectedGraph ug(4);
    ug.addEdge(0, 1);
    ug.addEdge(1, 2);
    ug.addEdge(2, 3);
    ug.addEdge(3, 0);
    ug.display();
    cout << "\n";
    
    // 2. Directed Graph Example
    cout << "2. DIRECTED GRAPH:\n";
    GraphTypes::DirectedGraph dg(4);
    dg.addEdge(0, 1);
    dg.addEdge(1, 2);
    dg.addEdge(2, 3);
    dg.addEdge(3, 0);
    dg.display();
    cout << "\n";
    
    // 3. Weighted Graph Example
    cout << "3. WEIGHTED GRAPH:\n";
    GraphTypes::WeightedGraph wg(4);
    wg.addEdge(0, 1, 10);
    wg.addEdge(1, 2, 20);
    wg.addEdge(2, 3, 30);
    wg.addEdge(3, 0, 40);
    wg.display();
    cout << "\n";
    
    // 4. Graph Properties Testing
    cout << "4. GRAPH PROPERTIES:\n";
    GraphTypes::GraphProperties gp(4);
    gp.addEdge(0, 1);
    gp.addEdge(1, 2);
    gp.addEdge(2, 3);
    
    cout << "Is Connected: " << (gp.isConnected() ? "Yes" : "No") << "\n";
    cout << "Has Cycle: " << (gp.hasCycle() ? "Yes" : "No") << "\n";
    cout << "Is Bipartite: " << (gp.isBipartite() ? "Yes" : "No") << "\n";
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Graph Representations:
   - Adjacency Matrix: O(V²) space, O(1) edge lookup
   - Adjacency List: O(V+E) space, O(degree) edge lookup
   - Edge List: O(E) space, O(E) edge lookup

2. When to use each type:
   - Directed: Dependencies, workflows, web links
   - Undirected: Social networks, road networks
   - Weighted: Shortest path, minimum cost problems
   - Unweighted: Connectivity, reachability problems

3. Special Graph Types:
   - Tree: Connected acyclic graph with V-1 edges
   - DAG: Directed Acyclic Graph (topological ordering)
   - Complete Graph: Every pair of vertices connected
   - Bipartite: Vertices can be colored with 2 colors

COMMON MISTAKES TO AVOID:
1. Confusing directed and undirected edge addition
2. Not handling self-loops and multiple edges
3. Incorrect space complexity analysis
4. Missing edge cases in property checking

RELATED PROBLEMS:
1. Graph Traversal (BFS/DFS)
2. Shortest Path Algorithms
3. Minimum Spanning Tree
4. Topological Sorting
5. Strongly Connected Components

REAL-WORLD APPLICATIONS:
1. Social Networks (undirected graphs)
2. Web Page Links (directed graphs)
3. Transportation Networks (weighted graphs)
4. Task Scheduling (DAGs)
5. Circuit Design (graphs with properties)
*/
