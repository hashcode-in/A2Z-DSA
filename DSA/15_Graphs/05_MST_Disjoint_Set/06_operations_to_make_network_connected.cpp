/*
PROBLEM: Number of Operations to Make Network Connected
DIFFICULTY: Medium
COMPANIES: Amazon, Microsoft, Google
LEETCODE: https://leetcode.com/problems/number-of-operations-to-make-network-connected/

PROBLEM STATEMENT:
There are n computers numbered from 0 to n-1 connected by ethernet cables connections forming a network where connections[i] = [a, b] represents a connection between computers a and b. Any computer can reach any other computer directly or indirectly through the network.

Given an initial computer network connections, you can extract certain cables between two directly connected computers, and place them between any pair of disconnected computers to make them directly connected. Return the minimum number of times you need to do this in order to make all the computers connected. If it's not possible, return -1.

Example 1:
Input: n = 4, connections = [[0,1],[0,2],[1,2]]
Output: 1
Explanation: Remove cable between computer 1 and 2 and place between computers 1 and 3.

Example 2:
Input: n = 6, connections = [[0,1],[0,2],[0,3],[1,2],[1,3]]
Output: 2
Explanation: Remove cable between computer 1 and 2 and place between computers 2 and 4. Remove cable between computer 0 and 1 and place between computers 0 and 5.

Example 3:
Input: n = 6, connections = [[0,1],[0,2],[0,3],[1,2]]
Output: -1
Explanation: There are not enough cables to connect all computers.

APPROACH & INTUITION:
This problem can be solved using the concept of connected components in a graph:

1. First, we need to determine if it's even possible to connect all computers. To connect n computers, we need at least n-1 cables. If we have fewer than n-1 connections, return -1.

2. Next, we need to find the number of connected components in the network. If there are k connected components, we need (k-1) additional connections to make all components connected to each other.

3. To find the number of connected components, we can use a Disjoint Set (Union-Find) data structure:
   - Initially, each computer is in its own set
   - For each connection, union the two computers
   - After processing all connections, count the number of distinct sets

4. The minimum number of operations needed is (number of connected components - 1).

TIME COMPLEXITY:
- Time Complexity: O(E + V), where E is the number of connections and V is the number of computers
- Space Complexity: O(V) for the disjoint set data structure

SDE II INTERVIEW FOCUS:
- Translating the problem into a graph problem
- Understanding the concept of connected components
- Applying Union-Find data structure efficiently
- Analyzing the minimum number of operations needed
*/

#include <bits/stdc++.h>
using namespace std;

class NetworkConnections {
private:
    // Disjoint Set (Union-Find) data structure
    class DisjointSet {
    private:
        vector<int> parent, rank;
        
    public:
        DisjointSet(int n) {
            parent.resize(n);
            rank.resize(n, 0);
            
            // Initialize each node as its own parent
            for (int i = 0; i < n; i++) {
                parent[i] = i;
            }
        }
        
        // Find the representative (or root) of the set that includes x
        int find(int x) {
            if (parent[x] != x) {
                parent[x] = find(parent[x]); // Path compression
            }
            return parent[x];
        }
        
        // Union by rank: Attach smaller rank tree under root of higher rank tree
        void unionSets(int x, int y) {
            int rootX = find(x);
            int rootY = find(y);
            
            if (rootX == rootY) {
                return; // Already in the same set
            }
            
            // Union by rank
            if (rank[rootX] < rank[rootY]) {
                parent[rootX] = rootY;
            } else if (rank[rootX] > rank[rootY]) {
                parent[rootY] = rootX;
            } else {
                parent[rootY] = rootX;
                rank[rootX]++;
            }
        }
        
        // Count the number of distinct sets
        int countComponents() {
            int count = 0;
            for (int i = 0; i < parent.size(); i++) {
                if (parent[i] == i) {
                    count++;
                }
            }
            return count;
        }
    };
    
public:
    // APPROACH 1: Using Disjoint Set (Union-Find)
    static int makeConnected(int n, vector<vector<int>>& connections) {
        // Check if we have enough cables
        int numConnections = connections.size();
        if (numConnections < n - 1) {
            return -1; // Not enough cables to connect all computers
        }
        
        // Initialize Disjoint Set
        DisjointSet ds(n);
        
        // Process all connections
        for (const auto& connection : connections) {
            int computer1 = connection[0];
            int computer2 = connection[1];
            
            ds.unionSets(computer1, computer2);
        }
        
        // Count the number of connected components
        int components = ds.countComponents();
        
        // Return the minimum number of operations needed
        return components - 1;
    }
    
    // APPROACH 2: Using DFS
    static int makeConnectedDFS(int n, vector<vector<int>>& connections) {
        // Check if we have enough cables
        int numConnections = connections.size();
        if (numConnections < n - 1) {
            return -1; // Not enough cables to connect all computers
        }
        
        // Build adjacency list
        vector<vector<int>> graph(n);
        for (const auto& connection : connections) {
            int computer1 = connection[0];
            int computer2 = connection[1];
            
            graph[computer1].push_back(computer2);
            graph[computer2].push_back(computer1);
        }
        
        // DFS to find connected components
        vector<bool> visited(n, false);
        int components = 0;
        
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                components++;
                dfs(graph, visited, i);
            }
        }
        
        // Return the minimum number of operations needed
        return components - 1;
    }
    
    // Helper function for DFS approach
    static void dfs(const vector<vector<int>>& graph, vector<bool>& visited, int node) {
        visited[node] = true;
        
        for (int neighbor : graph[node]) {
            if (!visited[neighbor]) {
                dfs(graph, visited, neighbor);
            }
        }
    }
    
    // APPROACH 3: Using BFS
    static int makeConnectedBFS(int n, vector<vector<int>>& connections) {
        // Check if we have enough cables
        int numConnections = connections.size();
        if (numConnections < n - 1) {
            return -1; // Not enough cables to connect all computers
        }
        
        // Build adjacency list
        vector<vector<int>> graph(n);
        for (const auto& connection : connections) {
            int computer1 = connection[0];
            int computer2 = connection[1];
            
            graph[computer1].push_back(computer2);
            graph[computer2].push_back(computer1);
        }
        
        // BFS to find connected components
        vector<bool> visited(n, false);
        int components = 0;
        
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                components++;
                bfs(graph, visited, i);
            }
        }
        
        // Return the minimum number of operations needed
        return components - 1;
    }
    
    // Helper function for BFS approach
    static void bfs(const vector<vector<int>>& graph, vector<bool>& visited, int start) {
        queue<int> q;
        q.push(start);
        visited[start] = true;
        
        while (!q.empty()) {
            int node = q.front();
            q.pop();
            
            for (int neighbor : graph[node]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }
    }
    
    // VARIATION 1: Count the number of redundant connections (cables that can be reused)
    static int countRedundantConnections(int n, vector<vector<int>>& connections) {
        // Initialize Disjoint Set
        DisjointSet ds(n);
        
        // Count redundant connections (connections that create cycles)
        int redundantConnections = 0;
        
        for (const auto& connection : connections) {
            int computer1 = connection[0];
            int computer2 = connection[1];
            
            // If computers are already in the same set, this connection is redundant
            if (ds.find(computer1) == ds.find(computer2)) {
                redundantConnections++;
            } else {
                ds.unionSets(computer1, computer2);
            }
        }
        
        return redundantConnections;
    }
    
    // VARIATION 2: Find all possible ways to make the network connected with minimum operations
    static vector<pair<pair<int, int>, pair<int, int>>> findPossibleReconnections(int n, vector<vector<int>>& connections) {
        // Check if we have enough cables
        int numConnections = connections.size();
        if (numConnections < n - 1) {
            return {}; // Not enough cables to connect all computers
        }
        
        // Build adjacency list and identify the connected components
        vector<vector<int>> graph(n);
        for (const auto& connection : connections) {
            int computer1 = connection[0];
            int computer2 = connection[1];
            
            graph[computer1].push_back(computer2);
            graph[computer2].push_back(computer1);
        }
        
        // Identify components
        vector<bool> visited(n, false);
        vector<vector<int>> components;
        
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                vector<int> component;
                dfsCollect(graph, visited, i, component);
                components.push_back(component);
            }
        }
        
        // Find redundant connections (cables that can be reused)
        DisjointSet ds(n);
        vector<pair<int, int>> redundantConnections;
        
        for (const auto& connection : connections) {
            int computer1 = connection[0];
            int computer2 = connection[1];
            
            // If computers are already in the same set, this connection is redundant
            if (ds.find(computer1) == ds.find(computer2)) {
                redundantConnections.push_back({computer1, computer2});
            } else {
                ds.unionSets(computer1, computer2);
            }
        }
        
        // Find all possible ways to reconnect
        vector<pair<pair<int, int>, pair<int, int>>> possibleReconnections;
        
        // For each pair of components, we need a cable to connect them
        // We can use redundant cables for this purpose
        for (int i = 0; i < components.size() - 1 && i < redundantConnections.size(); i++) {
            int computer1 = components[i][0];
            int computer2 = components[i+1][0];
            
            auto redundantCable = redundantConnections[i];
            possibleReconnections.push_back({redundantCable, {computer1, computer2}});
        }
        
        return possibleReconnections;
    }
    
    // Helper function for collecting components
    static void dfsCollect(const vector<vector<int>>& graph, vector<bool>& visited, int node, vector<int>& component) {
        visited[node] = true;
        component.push_back(node);
        
        for (int neighbor : graph[node]) {
            if (!visited[neighbor]) {
                dfsCollect(graph, visited, neighbor, component);
            }
        }
    }
};

// Test cases
int main() {
    cout << "=== NUMBER OF OPERATIONS TO MAKE NETWORK CONNECTED ===\n\n";
    
    // Test Case 1: Possible to connect all computers
    cout << "Test Case 1: Possible to connect all computers\n";
    vector<vector<int>> connections1 = {{0, 1}, {0, 2}, {1, 2}};
    int n1 = 4;
    
    cout << "Number of computers: " << n1 << endl;
    cout << "Connections: ";
    for (const auto& connection : connections1) {
        cout << "(" << connection[0] << "," << connection[1] << ") ";
    }
    cout << endl;
    
    int result1_unionFind = NetworkConnections::makeConnected(n1, connections1);
    int result1_dfs = NetworkConnections::makeConnectedDFS(n1, connections1);
    int result1_bfs = NetworkConnections::makeConnectedBFS(n1, connections1);
    
    cout << "Minimum operations needed (Union-Find): " << result1_unionFind << endl;
    cout << "Minimum operations needed (DFS): " << result1_dfs << endl;
    cout << "Minimum operations needed (BFS): " << result1_bfs << endl;
    
    // Test Case 2: Possible to connect all computers (another example)
    cout << "\nTest Case 2: Possible to connect all computers (another example)\n";
    vector<vector<int>> connections2 = {{0, 1}, {0, 2}, {0, 3}, {1, 2}, {1, 3}};
    int n2 = 6;
    
    cout << "Number of computers: " << n2 << endl;
    cout << "Connections: ";
    for (const auto& connection : connections2) {
        cout << "(" << connection[0] << "," << connection[1] << ") ";
    }
    cout << endl;
    
    int result2 = NetworkConnections::makeConnected(n2, connections2);
    cout << "Minimum operations needed: " << result2 << endl;
    
    // Test Case 3: Not possible to connect all computers
    cout << "\nTest Case 3: Not possible to connect all computers\n";
    vector<vector<int>> connections3 = {{0, 1}, {0, 2}, {0, 3}, {1, 2}};
    int n3 = 6;
    
    cout << "Number of computers: " << n3 << endl;
    cout << "Connections: ";
    for (const auto& connection : connections3) {
        cout << "(" << connection[0] << "," << connection[1] << ") ";
    }
    cout << endl;
    
    int result3 = NetworkConnections::makeConnected(n3, connections3);
    cout << "Minimum operations needed: " << result3 << endl;
    
    // Test Case 4: Count redundant connections
    cout << "\nTest Case 4: Count redundant connections\n";
    vector<vector<int>> connections4 = {{0, 1}, {0, 2}, {1, 2}, {2, 3}, {2, 4}, {3, 4}};
    int n4 = 5;
    
    cout << "Number of computers: " << n4 << endl;
    cout << "Connections: ";
    for (const auto& connection : connections4) {
        cout << "(" << connection[0] << "," << connection[1] << ") ";
    }
    cout << endl;
    
    int redundant4 = NetworkConnections::countRedundantConnections(n4, connections4);
    cout << "Number of redundant connections: " << redundant4 << endl;
    
    // Test Case 5: Find possible reconnections
    cout << "\nTest Case 5: Find possible reconnections\n";
    vector<vector<int>> connections5 = {{0, 1}, {0, 2}, {1, 2}, {3, 4}, {5, 6}};
    int n5 = 7;
    
    cout << "Number of computers: " << n5 << endl;
    cout << "Connections: ";
    for (const auto& connection : connections5) {
        cout << "(" << connection[0] << "," << connection[1] << ") ";
    }
    cout << endl;
    
    auto possibleReconnections5 = NetworkConnections::findPossibleReconnections(n5, connections5);
    cout << "Possible reconnections:" << endl;
    for (const auto& reconnection : possibleReconnections5) {
        cout << "Remove (" << reconnection.first.first << "," << reconnection.first.second << ") "
             << "and place between (" << reconnection.second.first << "," << reconnection.second.second << ")" << endl;
    }
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Problem Insight:
   - Understanding the key insight: To connect all computers, we need n-1 cables
   - Recognizing that the minimum number of operations is (# connected components - 1)
   - Identifying redundant connections that can be reused

2. Algorithm Selection:
   - Union-Find vs DFS vs BFS for finding connected components
   - Pros and cons of each approach
   - Time and space complexity differences

3. Implementation Details:
   - Efficient implementation of Disjoint Set data structure
   - Building the graph representation
   - Identifying and handling cycles

4. Edge Cases:
   - Not enough cables to connect all computers
   - Already fully connected network
   - Isolated computers with no connections

5. Extensions:
   - Identifying which specific cables to move and where to place them
   - Handling dynamic network changes
   - Optimizing for minimum total cable length

COMMON MISTAKES TO AVOID:
1. Not checking if there are enough cables first
2. Incorrectly counting the number of connected components
3. Forgetting to handle already connected components
4. Inefficient implementation of Union-Find without path compression or union by rank
5. Not considering that cables are bidirectional connections

RELATED PROBLEMS:
1. Number of Connected Components in an Undirected Graph
2. Redundant Connection
3. Most Stones Removed with Same Row or Column
4. Satisfiability of Equality Equations
5. Accounts Merge
*/
