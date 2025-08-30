/*
PROBLEM: Kosaraju's Algorithm
DIFFICULTY: Hard
COMPANIES: Amazon, Google, Microsoft, Facebook
RELATED TO: https://www.geeksforgeeks.org/strongly-connected-components/

PROBLEM STATEMENT:
A strongly connected component (SCC) of a directed graph is a maximal subgraph where every vertex is reachable from every other vertex in the subgraph.

Given a directed graph with n vertices and m edges, find all the strongly connected components in the graph.

Example:
Input: n = 5, edges = [[0,1],[1,2],[2,0],[1,3],[3,4]]
Output: [[0,1,2],[3],[4]]
Explanation: 
- Vertices 0, 1, and 2 form a cycle, so they are a strongly connected component.
- Vertices 3 and 4 are separate strongly connected components (as there's no path from 4 to 3).

APPROACH & INTUITION:
Kosaraju's algorithm is a linear time algorithm to find strongly connected components in a directed graph. It makes use of the depth-first search (DFS) algorithm and consists of the following steps:

1. Perform a DFS traversal of the graph and record the "finish time" of each vertex (or equivalently, the order of vertices when they're fully processed).
2. Transpose the graph (reverse all edges).
3. Perform another DFS traversal of the transposed graph, but start with vertices in decreasing order of finish time (from step 1).
4. Each DFS tree in step 3 is a strongly connected component.

The key insight behind this algorithm is that:
- The original graph's DFS finish times help identify "sink SCCs" (SCCs with no edges leaving them) in the transposed graph.
- In the transposed graph, if we start DFS from a vertex in a sink SCC, we'll visit all vertices in that SCC but no vertices in other SCCs.

TIME COMPLEXITY:
- Time Complexity: O(V + E) where V is the number of vertices and E is the number of edges
- Space Complexity: O(V) for storing the stack, visited arrays, and the adjacency list

SDE II INTERVIEW FOCUS:
- Understanding the concept of strongly connected components
- Implementing Kosaraju's algorithm correctly
- Handling various edge cases (disconnected graphs, singleton SCCs)
- Analyzing the time and space complexity
*/

#include <bits/stdc++.h>
using namespace std;

class KosarajuAlgorithm {
private:
    // Helper function for the first DFS pass to fill the stack
    static void fillOrder(int u, vector<bool>& visited, vector<vector<int>>& adj, stack<int>& stack) {
        visited[u] = true;
        
        for (int v : adj[u]) {
            if (!visited[v]) {
                fillOrder(v, visited, adj, stack);
            }
        }
        
        // Push vertex to stack when all its adjacent vertices are processed
        stack.push(u);
    }
    
    // Helper function for the second DFS pass to find SCCs
    static void dfsUtil(int u, vector<bool>& visited, vector<vector<int>>& transposeAdj, vector<int>& component) {
        visited[u] = true;
        component.push_back(u);
        
        for (int v : transposeAdj[u]) {
            if (!visited[v]) {
                dfsUtil(v, visited, transposeAdj, component);
            }
        }
    }
    
public:
    // Find all strongly connected components
    static vector<vector<int>> findSCCs(int n, vector<vector<int>>& edges) {
        // Build the adjacency list for the original graph
        vector<vector<int>> adj(n);
        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            adj[u].push_back(v);
        }
        
        // Step 1: Perform DFS and fill the stack according to finish times
        stack<int> stack;
        vector<bool> visited(n, false);
        
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                fillOrder(i, visited, adj, stack);
            }
        }
        
        // Step 2: Create the transpose graph (reverse all edges)
        vector<vector<int>> transposeAdj(n);
        for (int i = 0; i < n; i++) {
            for (int j : adj[i]) {
                transposeAdj[j].push_back(i);
            }
        }
        
        // Step 3: Perform DFS on the transpose graph according to the stack order
        vector<vector<int>> sccs;
        fill(visited.begin(), visited.end(), false);
        
        while (!stack.empty()) {
            int u = stack.top();
            stack.pop();
            
            if (!visited[u]) {
                vector<int> component;
                dfsUtil(u, visited, transposeAdj, component);
                sccs.push_back(component);
            }
        }
        
        return sccs;
    }
    
    // VARIATION 1: Count the number of SCCs
    static int countSCCs(int n, vector<vector<int>>& edges) {
        vector<vector<int>> sccs = findSCCs(n, edges);
        return sccs.size();
    }
    
    // VARIATION 2: Find the largest SCC
    static vector<int> findLargestSCC(int n, vector<vector<int>>& edges) {
        vector<vector<int>> sccs = findSCCs(n, edges);
        
        if (sccs.empty()) {
            return {};
        }
        
        int maxSize = 0;
        vector<int> largestSCC;
        
        for (const auto& scc : sccs) {
            if (scc.size() > maxSize) {
                maxSize = scc.size();
                largestSCC = scc;
            }
        }
        
        return largestSCC;
    }
    
    // VARIATION 3: Check if the graph is strongly connected
    static bool isStronglyConnected(int n, vector<vector<int>>& edges) {
        vector<vector<int>> sccs = findSCCs(n, edges);
        return sccs.size() == 1 && sccs[0].size() == n;
    }
    
    // VARIATION 4: Convert a directed graph to a strongly connected graph by adding minimum edges
    static vector<vector<int>> minEdgesToMakeStronglyConnected(int n, vector<vector<int>>& edges) {
        // Step 1: Find SCCs
        vector<vector<int>> sccs = findSCCs(n, edges);
        
        // If the graph is already strongly connected, no edges needed
        if (sccs.size() == 1) {
            return {};
        }
        
        // Step 2: Create a condensation graph (SCCs as nodes)
        vector<vector<int>> condensationGraph(sccs.size());
        
        // Map each vertex to its SCC index
        unordered_map<int, int> vertexToSCC;
        for (int i = 0; i < sccs.size(); i++) {
            for (int vertex : sccs[i]) {
                vertexToSCC[vertex] = i;
            }
        }
        
        // Build the condensation graph
        vector<vector<bool>> adjMatrix(sccs.size(), vector<bool>(sccs.size(), false));
        
        // Build the adjacency list for the original graph
        vector<vector<int>> adj(n);
        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            adj[u].push_back(v);
        }
        
        // Find edges between different SCCs
        for (int i = 0; i < n; i++) {
            int sccU = vertexToSCC[i];
            
            for (int j : adj[i]) {
                int sccV = vertexToSCC[j];
                
                if (sccU != sccV) {
                    adjMatrix[sccU][sccV] = true;
                }
            }
        }
        
        // Step 3: Find in-degree and out-degree of each SCC
        vector<bool> hasIncoming(sccs.size(), false);
        vector<bool> hasOutgoing(sccs.size(), false);
        
        for (int i = 0; i < sccs.size(); i++) {
            for (int j = 0; j < sccs.size(); j++) {
                if (i != j) {
                    if (adjMatrix[i][j]) {
                        hasOutgoing[i] = true;
                        hasIncoming[j] = true;
                    }
                }
            }
        }
        
        // Step 4: Count SCCs with no incoming or no outgoing edges
        int sourceSCCs = 0;
        int sinkSCCs = 0;
        
        for (int i = 0; i < sccs.size(); i++) {
            if (!hasIncoming[i]) {
                sourceSCCs++;
            }
            if (!hasOutgoing[i]) {
                sinkSCCs++;
            }
        }
        
        // Step 5: Find edges to add
        int edgesToAdd = max(sourceSCCs, sinkSCCs);
        
        // Return representative vertices from each SCC to add edges between
        vector<vector<int>> edgesToAddList;
        
        // Add edges from sink SCCs to source SCCs to make the graph strongly connected
        int sourceIndex = 0;
        int sinkIndex = 0;
        
        while (edgesToAdd > 0) {
            // Find a source SCC
            while (sourceIndex < sccs.size() && hasIncoming[sourceIndex]) {
                sourceIndex++;
            }
            
            // Find a sink SCC
            while (sinkIndex < sccs.size() && hasOutgoing[sinkIndex]) {
                sinkIndex++;
            }
            
            // Add an edge from a vertex in the sink SCC to a vertex in the source SCC
            if (sourceIndex < sccs.size() && sinkIndex < sccs.size()) {
                edgesToAddList.push_back({sccs[sinkIndex][0], sccs[sourceIndex][0]});
                
                // Update the condensation graph
                hasOutgoing[sinkIndex] = true;
                hasIncoming[sourceIndex] = true;
            }
            
            edgesToAdd--;
        }
        
        return edgesToAddList;
    }
    
    // VARIATION 5: Find the condensation graph (SCC graph)
    static pair<vector<vector<int>>, vector<vector<int>>> findCondensationGraph(int n, vector<vector<int>>& edges) {
        // Step 1: Find SCCs
        vector<vector<int>> sccs = findSCCs(n, edges);
        
        // Step 2: Create a condensation graph (SCCs as nodes)
        vector<vector<int>> condensationGraph(sccs.size());
        
        // Map each vertex to its SCC index
        unordered_map<int, int> vertexToSCC;
        for (int i = 0; i < sccs.size(); i++) {
            for (int vertex : sccs[i]) {
                vertexToSCC[vertex] = i;
            }
        }
        
        // Build the condensation graph
        set<pair<int, int>> condensationEdges;
        
        // Build the adjacency list for the original graph
        vector<vector<int>> adj(n);
        for (const auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];
            adj[u].push_back(v);
        }
        
        // Find edges between different SCCs
        for (int i = 0; i < n; i++) {
            int sccU = vertexToSCC[i];
            
            for (int j : adj[i]) {
                int sccV = vertexToSCC[j];
                
                if (sccU != sccV) {
                    condensationEdges.insert({sccU, sccV});
                }
            }
        }
        
        // Convert to adjacency list
        vector<vector<int>> condensationEdgesList;
        for (const auto& edge : condensationEdges) {
            condensationGraph[edge.first].push_back(edge.second);
            condensationEdgesList.push_back({edge.first, edge.second});
        }
        
        return {sccs, condensationEdgesList};
    }
};

// Test cases
int main() {
    cout << "=== KOSARAJU'S ALGORITHM ===\n\n";
    
    // Test Case 1: Simple directed graph with SCCs
    cout << "Test Case 1: Simple directed graph with SCCs\n";
    int n1 = 5;
    vector<vector<int>> edges1 = {{0, 1}, {1, 2}, {2, 0}, {1, 3}, {3, 4}};
    
    cout << "Graph with " << n1 << " vertices and edges: ";
    for (const auto& edge : edges1) {
        cout << "(" << edge[0] << "," << edge[1] << ") ";
    }
    cout << endl;
    
    vector<vector<int>> sccs1 = KosarajuAlgorithm::findSCCs(n1, edges1);
    
    cout << "Strongly Connected Components: " << endl;
    for (int i = 0; i < sccs1.size(); i++) {
        cout << "SCC " << i + 1 << ": ";
        for (int vertex : sccs1[i]) {
            cout << vertex << " ";
        }
        cout << endl;
    }
    
    // Test Case 2: Strongly connected graph (single SCC)
    cout << "\nTest Case 2: Strongly connected graph (single SCC)\n";
    int n2 = 4;
    vector<vector<int>> edges2 = {{0, 1}, {1, 2}, {2, 3}, {3, 0}};
    
    cout << "Graph with " << n2 << " vertices and edges: ";
    for (const auto& edge : edges2) {
        cout << "(" << edge[0] << "," << edge[1] << ") ";
    }
    cout << endl;
    
    vector<vector<int>> sccs2 = KosarajuAlgorithm::findSCCs(n2, edges2);
    
    cout << "Strongly Connected Components: " << endl;
    for (int i = 0; i < sccs2.size(); i++) {
        cout << "SCC " << i + 1 << ": ";
        for (int vertex : sccs2[i]) {
            cout << vertex << " ";
        }
        cout << endl;
    }
    
    // Test Case 3: Directed acyclic graph (DAG) with no SCCs of size > 1
    cout << "\nTest Case 3: Directed acyclic graph (DAG) with no SCCs of size > 1\n";
    int n3 = 5;
    vector<vector<int>> edges3 = {{0, 1}, {1, 2}, {2, 3}, {3, 4}};
    
    cout << "Graph with " << n3 << " vertices and edges: ";
    for (const auto& edge : edges3) {
        cout << "(" << edge[0] << "," << edge[1] << ") ";
    }
    cout << endl;
    
    vector<vector<int>> sccs3 = KosarajuAlgorithm::findSCCs(n3, edges3);
    
    cout << "Strongly Connected Components: " << endl;
    for (int i = 0; i < sccs3.size(); i++) {
        cout << "SCC " << i + 1 << ": ";
        for (int vertex : sccs3[i]) {
            cout << vertex << " ";
        }
        cout << endl;
    }
    
    // Test Case 4: Count SCCs
    cout << "\nTest Case 4: Count SCCs\n";
    int n4 = 7;
    vector<vector<int>> edges4 = {
        {0, 1}, {1, 2}, {2, 0}, // SCC 1
        {2, 3}, {3, 4}, {4, 5}, {5, 3}, // SCC 2
        {5, 6} // Vertex 6 is its own SCC
    };
    
    int count4 = KosarajuAlgorithm::countSCCs(n4, edges4);
    cout << "Number of strongly connected components: " << count4 << endl;
    
    // Test Case 5: Find the largest SCC
    cout << "\nTest Case 5: Find the largest SCC\n";
    int n5 = 8;
    vector<vector<int>> edges5 = {
        {0, 1}, {1, 2}, {2, 0}, // SCC of size 3
        {2, 3}, 
        {3, 4}, {4, 5}, {5, 6}, {6, 3} // SCC of size 4
    };
    
    vector<int> largestSCC5 = KosarajuAlgorithm::findLargestSCC(n5, edges5);
    
    cout << "Largest strongly connected component: ";
    for (int vertex : largestSCC5) {
        cout << vertex << " ";
    }
    cout << endl;
    
    // Test Case 6: Check if the graph is strongly connected
    cout << "\nTest Case 6: Check if the graph is strongly connected\n";
    int n6_1 = 4;
    vector<vector<int>> edges6_1 = {{0, 1}, {1, 2}, {2, 3}, {3, 0}}; // Strongly connected
    
    bool isStronglyConnected6_1 = KosarajuAlgorithm::isStronglyConnected(n6_1, edges6_1);
    cout << "Is graph 1 strongly connected? " << (isStronglyConnected6_1 ? "Yes" : "No") << endl;
    
    int n6_2 = 5;
    vector<vector<int>> edges6_2 = {{0, 1}, {1, 2}, {2, 0}, {1, 3}, {3, 4}}; // Not strongly connected
    
    bool isStronglyConnected6_2 = KosarajuAlgorithm::isStronglyConnected(n6_2, edges6_2);
    cout << "Is graph 2 strongly connected? " << (isStronglyConnected6_2 ? "Yes" : "No") << endl;
    
    // Test Case 7: Find minimum edges to make the graph strongly connected
    cout << "\nTest Case 7: Find minimum edges to make the graph strongly connected\n";
    int n7 = 5;
    vector<vector<int>> edges7 = {{0, 1}, {1, 2}, {2, 0}, {1, 3}, {3, 4}};
    
    vector<vector<int>> edgesToAdd7 = KosarajuAlgorithm::minEdgesToMakeStronglyConnected(n7, edges7);
    
    cout << "Edges to add to make the graph strongly connected: ";
    for (const auto& edge : edgesToAdd7) {
        cout << "(" << edge[0] << "," << edge[1] << ") ";
    }
    cout << endl;
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Strongly Connected Components:
   - A strongly connected component (SCC) is a maximal subgraph where every vertex is reachable from every other vertex
   - SCCs form a partition of the vertices in a directed graph
   - In real-world networks, SCCs can represent related concepts, communities, or tightly coupled components

2. Kosaraju's Algorithm:
   - Linear time algorithm (O(V+E)) to find all SCCs in a directed graph
   - Performs two DFS passes: one on the original graph and one on the transposed graph
   - Uses the finish times from the first DFS to guide the second DFS
   - Provides a simple and elegant way to identify SCCs

3. Applications:
   - Social Network Analysis: Identifying communities in social networks
   - Compiler Design: Analyzing dependencies in program components
   - Database Design: Determining relationships between tables
   - Communication Networks: Analyzing connectivity patterns

4. Edge Cases and Optimizations:
   - Handling disconnected graphs
   - Dealing with singleton SCCs (vertices with no self-loops)
   - Optimization for sparse graphs using adjacency lists
   - Early termination when checking if a graph is strongly connected

5. Extensions:
   - Finding the condensation graph (graph of SCCs)
   - Computing the minimum number of edges to add to make a graph strongly connected
   - Identifying articulation points within SCCs
   - Computing 2-edge and 2-vertex connected components

COMMON MISTAKES TO AVOID:
1. Not reversing the edges correctly when creating the transpose graph
2. Confusing the order of DFS traversals (first on original, then on transpose)
3. Not properly processing the stack of finish times
4. Incorrectly handling disconnected components
5. Confusing strongly connected components with weakly connected components

RELATED PROBLEMS:
1. Bridges in Graph
2. Articulation Points
3. Biconnected Components
4. Euler Circuit in Directed Graph
5. Minimum Spanning Tree with Constraints
*/
