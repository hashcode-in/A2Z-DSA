/*
PROBLEM: Graph Representation | C++
DIFFICULTY: Easy
COMPANIES: Google, Amazon, Microsoft, Facebook, Apple
LEETCODE: N/A (Fundamental Concept)

PROBLEM STATEMENT:
Implement different ways to represent graphs in C++:
1. Adjacency Matrix
2. Adjacency List
3. Edge List
4. Incidence Matrix
Compare their space and time complexities for various operations.

APPROACH & INTUITION:
Different representations have different trade-offs:
- Adjacency Matrix: Fast edge lookup, high space usage
- Adjacency List: Space efficient, fast traversal
- Edge List: Minimal space, slow for most operations
- Incidence Matrix: Rarely used, good for edge-centric operations

TIME COMPLEXITY: 
- Matrix: O(1) edge check, O(V) add vertex, O(V²) space
- List: O(degree) edge check, O(1) add vertex, O(V+E) space
- Edge List: O(E) edge check, O(1) add edge, O(E) space

SPACE COMPLEXITY: O(V²) for matrix, O(V+E) for list, O(E) for edge list

SDE II INTERVIEW FOCUS:
- When to use each representation
- Trade-offs between time and space
- Implementation details and edge cases
- Converting between representations

VARIATIONS:
1. Weighted vs unweighted graphs
2. Directed vs undirected graphs
3. Sparse vs dense graphs
4. Dynamic graph modifications
*/

#include <bits/stdc++.h>
using namespace std;

class GraphRepresentations {
public:
    // 1. ADJACENCY MATRIX REPRESENTATION
    // Best for: Dense graphs, frequent edge queries
    // Space: O(V²), Edge Query: O(1), Add Edge: O(1)
    class AdjacencyMatrix {
    private:
        vector<vector<int>> matrix;
        int vertices;
        bool isDirected;
        
    public:
        AdjacencyMatrix(int v, bool directed = false) 
            : vertices(v), isDirected(directed) {
            matrix.assign(v, vector<int>(v, 0));
        }
        
        // Add edge between u and v
        void addEdge(int u, int v, int weight = 1) {
            if (u >= 0 && u < vertices && v >= 0 && v < vertices) {
                matrix[u][v] = weight;
                if (!isDirected) {
                    matrix[v][u] = weight;
                }
            }
        }
        
        // Remove edge between u and v
        void removeEdge(int u, int v) {
            if (u >= 0 && u < vertices && v >= 0 && v < vertices) {
                matrix[u][v] = 0;
                if (!isDirected) {
                    matrix[v][u] = 0;
                }
            }
        }
        
        // Check if edge exists
        bool hasEdge(int u, int v) const {
            if (u >= 0 && u < vertices && v >= 0 && v < vertices) {
                return matrix[u][v] != 0;
            }
            return false;
        }
        
        // Get edge weight
        int getWeight(int u, int v) const {
            if (hasEdge(u, v)) {
                return matrix[u][v];
            }
            return 0;
        }
        
        // Get all neighbors of a vertex
        vector<int> getNeighbors(int u) {
            vector<int> neighbors;
            if (u >= 0 && u < vertices) {
                for (int v = 0; v < vertices; v++) {
                    if (matrix[u][v] != 0) {
                        neighbors.push_back(v);
                    }
                }
            }
            return neighbors;
        }
        
        // Display the matrix
        void display() {
            cout << "Adjacency Matrix:\n";
            cout << "   ";
            for (int i = 0; i < vertices; i++) {
                cout << i << " ";
            }
            cout << "\n";
            
            for (int i = 0; i < vertices; i++) {
                cout << i << ": ";
                for (int j = 0; j < vertices; j++) {
                    cout << matrix[i][j] << " ";
                }
                cout << "\n";
            }
        }
        
        // Get degree of a vertex
        int getDegree(int u) {
            int degree = 0;
            if (u >= 0 && u < vertices) {
                for (int v = 0; v < vertices; v++) {
                    if (matrix[u][v] != 0) {
                        degree++;
                    }
                }
            }
            return degree;
        }
    };
    
    // 2. ADJACENCY LIST REPRESENTATION
    // Best for: Sparse graphs, graph traversals
    // Space: O(V+E), Edge Query: O(degree), Add Edge: O(1)
    class AdjacencyList {
    private:
        vector<vector<pair<int, int>>> adjList; // {neighbor, weight}
        int vertices;
        bool isDirected;
        
    public:
        AdjacencyList(int v, bool directed = false) 
            : vertices(v), isDirected(directed) {
            adjList.resize(v);
        }
        
        // Add edge between u and v
        void addEdge(int u, int v, int weight = 1) {
            if (u >= 0 && u < vertices && v >= 0 && v < vertices) {
                adjList[u].push_back({v, weight});
                if (!isDirected) {
                    adjList[v].push_back({u, weight});
                }
            }
        }
        
        // Remove edge between u and v
        void removeEdge(int u, int v) {
            if (u >= 0 && u < vertices && v >= 0 && v < vertices) {
                adjList[u].erase(
                    remove_if(adjList[u].begin(), adjList[u].end(),
                        [v](const pair<int, int>& p) { return p.first == v; }),
                    adjList[u].end()
                );
                
                if (!isDirected) {
                    adjList[v].erase(
                        remove_if(adjList[v].begin(), adjList[v].end(),
                            [u](const pair<int, int>& p) { return p.first == u; }),
                        adjList[v].end()
                    );
                }
            }
        }
        
        // Check if edge exists
        bool hasEdge(int u, int v) {
            if (u >= 0 && u < vertices && v >= 0 && v < vertices) {
                for (const auto& edge : adjList[u]) {
                    if (edge.first == v) {
                        return true;
                    }
                }
            }
            return false;
        }
        
        // Get edge weight
        int getWeight(int u, int v) {
            if (u >= 0 && u < vertices && v >= 0 && v < vertices) {
                for (const auto& edge : adjList[u]) {
                    if (edge.first == v) {
                        return edge.second;
                    }
                }
            }
            return 0;
        }
        
        // Get all neighbors of a vertex
        vector<pair<int, int>> getNeighbors(int u) const {
            if (u >= 0 && u < vertices) {
                return adjList[u];
            }
            return {};
        }
        
        // Display the adjacency list
        void display() {
            cout << "Adjacency List:\n";
            for (int i = 0; i < vertices; i++) {
                cout << i << " -> ";
                for (const auto& edge : adjList[i]) {
                    cout << "(" << edge.first << "," << edge.second << ") ";
                }
                cout << "\n";
            }
        }
        
        // Get degree of a vertex
        int getDegree(int u) {
            if (u >= 0 && u < vertices) {
                return adjList[u].size();
            }
            return 0;
        }
        
        // Get total number of edges
        int getEdgeCount() {
            int count = 0;
            for (int i = 0; i < vertices; i++) {
                count += adjList[i].size();
            }
            return isDirected ? count : count / 2;
        }
    };
    
    // 3. EDGE LIST REPRESENTATION
    // Best for: Algorithms that process edges (Kruskal's MST)
    // Space: O(E), Edge Query: O(E), Add Edge: O(1)
    struct Edge {
        int u, v, weight;
        Edge(int u, int v, int w = 1) : u(u), v(v), weight(w) {}
        
        bool operator<(const Edge& other) const {
            return weight < other.weight;
        }
    };
    
    class EdgeList {
    private:
        vector<Edge> edges;
        int vertices;
        bool isDirected;
        
    public:
        EdgeList(int v, bool directed = false) 
            : vertices(v), isDirected(directed) {}
        
        // Add edge between u and v
        void addEdge(int u, int v, int weight = 1) {
            if (u >= 0 && u < vertices && v >= 0 && v < vertices) {
                edges.emplace_back(u, v, weight);
                if (!isDirected && u != v) {
                    edges.emplace_back(v, u, weight);
                }
            }
        }
        
        // Check if edge exists
        bool hasEdge(int u, int v) {
            for (const auto& edge : edges) {
                if (edge.u == u && edge.v == v) {
                    return true;
                }
            }
            return false;
        }
        
        // Get all edges
        const vector<Edge>& getEdges() const {
            return edges;
        }
        
        // Sort edges by weight (useful for MST algorithms)
        void sortByWeight() {
            sort(edges.begin(), edges.end());
        }
        
        // Display all edges
        void display() {
            cout << "Edge List:\n";
            for (const auto& edge : edges) {
                cout << "(" << edge.u << " -> " << edge.v 
                     << ", weight: " << edge.weight << ")\n";
            }
        }
        
        // Get edge count
        int getEdgeCount() {
            return edges.size();
        }
    };
    
    // 4. CONVERSION UTILITIES
    class GraphConverter {
    public:
        // Convert Adjacency Matrix to Adjacency List
        static AdjacencyList matrixToList(const AdjacencyMatrix& matrix, int vertices, bool directed) {
            AdjacencyList list(vertices, directed);
            for (int i = 0; i < vertices; i++) {
                for (int j = 0; j < vertices; j++) {
                    if (matrix.hasEdge(i, j)) {
                        list.addEdge(i, j, matrix.getWeight(i, j));
                    }
                }
            }
            return list;
        }
        
        // Convert Adjacency List to Edge List
        static EdgeList listToEdgeList(const AdjacencyList& list, int vertices, bool directed) {
            EdgeList edgeList(vertices, directed);
            for (int i = 0; i < vertices; i++) {
                for (const auto& edge : list.getNeighbors(i)) {
                    if (directed || i <= edge.first) { // Avoid duplicates in undirected
                        edgeList.addEdge(i, edge.first, edge.second);
                    }
                }
            }
            return edgeList;
        }
    };
};

// Demonstration and performance comparison
int main() {
    cout << "=== GRAPH REPRESENTATIONS COMPARISON ===\n\n";
    
    const int V = 5;
    
    // 1. Adjacency Matrix Example
    cout << "1. ADJACENCY MATRIX REPRESENTATION:\n";
    GraphRepresentations::AdjacencyMatrix matrix(V, false);
    matrix.addEdge(0, 1, 10);
    matrix.addEdge(1, 2, 20);
    matrix.addEdge(2, 3, 30);
    matrix.addEdge(3, 4, 40);
    matrix.addEdge(4, 0, 50);
    matrix.display();
    cout << "Edge (0,1) exists: " << (matrix.hasEdge(0, 1) ? "Yes" : "No") << "\n";
    cout << "Degree of vertex 0: " << matrix.getDegree(0) << "\n\n";
    
    // 2. Adjacency List Example
    cout << "2. ADJACENCY LIST REPRESENTATION:\n";
    GraphRepresentations::AdjacencyList list(V, false);
    list.addEdge(0, 1, 10);
    list.addEdge(1, 2, 20);
    list.addEdge(2, 3, 30);
    list.addEdge(3, 4, 40);
    list.addEdge(4, 0, 50);
    list.display();
    cout << "Edge (0,1) exists: " << (list.hasEdge(0, 1) ? "Yes" : "No") << "\n";
    cout << "Degree of vertex 0: " << list.getDegree(0) << "\n";
    cout << "Total edges: " << list.getEdgeCount() << "\n\n";
    
    // 3. Edge List Example
    cout << "3. EDGE LIST REPRESENTATION:\n";
    GraphRepresentations::EdgeList edgeList(V, false);
    edgeList.addEdge(0, 1, 10);
    edgeList.addEdge(1, 2, 20);
    edgeList.addEdge(2, 3, 30);
    edgeList.addEdge(3, 4, 40);
    edgeList.addEdge(4, 0, 50);
    edgeList.display();
    cout << "Edge (0,1) exists: " << (edgeList.hasEdge(0, 1) ? "Yes" : "No") << "\n";
    cout << "Total edges: " << edgeList.getEdgeCount() << "\n\n";
    
    // 4. Sorted Edge List (useful for MST)
    cout << "4. SORTED EDGE LIST (by weight):\n";
    edgeList.sortByWeight();
    edgeList.display();
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Space Complexity Comparison:
   - Adjacency Matrix: O(V²) - always uses same space regardless of edges
   - Adjacency List: O(V + E) - space grows with number of edges
   - Edge List: O(E) - minimal space, only stores existing edges

2. Time Complexity for Common Operations:
   Operation          | Matrix | List    | Edge List
   -------------------|--------|---------|----------
   Add Edge           | O(1)   | O(1)    | O(1)
   Remove Edge        | O(1)   | O(V)    | O(E)
   Check Edge         | O(1)   | O(V)    | O(E)
   Get Neighbors      | O(V)   | O(1)    | O(E)
   Space Usage        | O(V²)  | O(V+E)  | O(E)

3. When to Use Each:
   - Matrix: Dense graphs, frequent edge queries, small graphs
   - List: Sparse graphs, graph traversals, most general purpose
   - Edge List: MST algorithms, edge-centric operations

4. Memory Access Patterns:
   - Matrix: Better cache locality for dense graphs
   - List: Better for sparse graphs, less memory waste
   - Edge List: Sequential access, good for sorting operations

COMMON MISTAKES TO AVOID:
1. Using adjacency matrix for sparse graphs (memory waste)
2. Not handling directed vs undirected graphs correctly
3. Forgetting to update both directions in undirected graphs
4. Not considering the specific operations needed for the problem

RELATED PROBLEMS:
1. Graph Traversal (BFS/DFS) - List is preferred
2. Shortest Path - Matrix for dense, List for sparse
3. Minimum Spanning Tree - Edge List for Kruskal's
4. All Pairs Shortest Path - Matrix for Floyd-Warshall

REAL-WORLD APPLICATIONS:
1. Social Networks - Adjacency List (sparse connections)
2. Road Networks - Adjacency List with weights
3. Circuit Design - Adjacency Matrix (dense connections)
4. Network Routing - Various based on network density
*/
