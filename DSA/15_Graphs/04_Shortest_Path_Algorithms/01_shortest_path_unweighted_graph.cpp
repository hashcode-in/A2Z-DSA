/*
PROBLEM: Shortest Path in Unweighted Graph
DIFFICULTY: Hard
COMPANIES: Amazon, Google, Microsoft, Facebook
LEETCODE: Similar to https://leetcode.com/problems/shortest-path-in-binary-matrix/

PROBLEM STATEMENT:
Given an unweighted graph represented as an adjacency list and a source vertex 'src',
find the shortest path from 'src' to all other vertices in the graph.
Since the graph is unweighted, the shortest path is the one with the minimum number of edges.

Example:
Input: Graph with edges [(0,1), (0,3), (1,2), (3,4), (3,7), (4,5), (4,6), (4,7), (5,6), (6,7)]
       Source = 0
Output: Shortest distances: [0, 1, 2, 1, 2, 3, 3, 2]
        Shortest paths:
        0 -> 0
        0 -> 1
        0 -> 1 -> 2
        0 -> 3
        0 -> 3 -> 4
        0 -> 3 -> 4 -> 5
        0 -> 3 -> 4 -> 6
        0 -> 3 -> 7

APPROACH & INTUITION:
For unweighted graphs, BFS is the optimal algorithm to find the shortest path:
1. Use a queue to keep track of vertices to visit
2. Start BFS from the source vertex
3. For each vertex, explore all its adjacent vertices
4. If an adjacent vertex hasn't been visited yet, set its distance and add it to the queue
5. Keep track of the parent of each vertex to reconstruct the shortest path

TIME COMPLEXITY: O(V + E) where V is the number of vertices and E is the number of edges
SPACE COMPLEXITY: O(V) for the queue, visited array, and distance array

SDE II INTERVIEW FOCUS:
- Understanding why BFS works for shortest paths in unweighted graphs
- Implementation details of the BFS algorithm for shortest paths
- Edge cases handling (disconnected components, source not in graph)
- Path reconstruction from the parent array

VARIATIONS:
1. Find all shortest paths between source and destination (there may be multiple paths with the same length)
2. Check if a path exists with a length less than or equal to a given threshold
3. Find the shortest path from source to destination with a condition (e.g., avoiding certain vertices)
*/

#include <bits/stdc++.h>
using namespace std;

class ShortestPathUnweighted {
public:
    // APPROACH 1: BFS for Shortest Path in Unweighted Graph
    static vector<int> shortestPath(vector<vector<int>>& adj, int src, int n) {
        // Initialize distances to all vertices as infinite
        vector<int> dist(n, INT_MAX);
        
        // Distance to source vertex is 0
        dist[src] = 0;
        
        // Create a queue for BFS
        queue<int> q;
        q.push(src);
        
        // BFS algorithm
        while (!q.empty()) {
            // Dequeue a vertex from queue
            int u = q.front();
            q.pop();
            
            // Get all adjacent vertices of the dequeued vertex u
            for (int v : adj[u]) {
                // If this adjacent node is unvisited
                if (dist[v] == INT_MAX) {
                    // Update distance for this adjacent node
                    dist[v] = dist[u] + 1;
                    q.push(v);
                }
            }
        }
        
        return dist;
    }
    
    // APPROACH 2: BFS with Path Reconstruction
    static pair<vector<int>, vector<int>> shortestPathWithParent(vector<vector<int>>& adj, int src, int n) {
        // Initialize distances to all vertices as infinite and parents as -1
        vector<int> dist(n, INT_MAX);
        vector<int> parent(n, -1);
        
        // Distance to source vertex is 0
        dist[src] = 0;
        
        // Create a queue for BFS
        queue<int> q;
        q.push(src);
        
        // BFS algorithm
        while (!q.empty()) {
            // Dequeue a vertex from queue
            int u = q.front();
            q.pop();
            
            // Get all adjacent vertices of the dequeued vertex u
            for (int v : adj[u]) {
                // If this adjacent node is unvisited
                if (dist[v] == INT_MAX) {
                    // Update distance and parent for this adjacent node
                    dist[v] = dist[u] + 1;
                    parent[v] = u;
                    q.push(v);
                }
            }
        }
        
        return {dist, parent};
    }
    
    // Helper function to reconstruct path from source to destination
    static vector<int> reconstructPath(vector<int>& parent, int src, int dest) {
        vector<int> path;
        
        // If destination is unreachable
        if (parent[dest] == -1 && src != dest) {
            return path; // Return empty path
        }
        
        // Start from destination and go back to source using parent array
        for (int at = dest; at != -1; at = parent[at]) {
            path.push_back(at);
        }
        
        // Reverse the path to get it from source to destination
        reverse(path.begin(), path.end());
        
        return path;
    }
    
    // VARIATION 1: Find all shortest paths between source and destination
    static vector<vector<int>> allShortestPaths(vector<vector<int>>& adj, int src, int dest, int n) {
        // First find the shortest distance
        vector<int> dist = shortestPath(adj, src, n);
        
        // If destination is unreachable
        if (dist[dest] == INT_MAX) {
            return {}; // Return empty vector
        }
        
        // Use BFS to find all paths of length dist[dest]
        vector<vector<int>> allPaths;
        queue<vector<int>> q;
        q.push({src}); // Start with source
        
        while (!q.empty()) {
            vector<int> path = q.front();
            q.pop();
            
            int last = path.back();
            
            // If we've reached the destination with the shortest path length
            if (last == dest && path.size() - 1 == dist[dest]) {
                allPaths.push_back(path);
                continue;
            }
            
            // If the path is already longer than the shortest path, skip
            if (path.size() - 1 > dist[dest]) {
                continue;
            }
            
            // Explore all neighbors
            for (int neighbor : adj[last]) {
                // Check if this neighbor would make a valid path
                if (find(path.begin(), path.end(), neighbor) == path.end()) {
                    vector<int> newPath = path;
                    newPath.push_back(neighbor);
                    q.push(newPath);
                }
            }
        }
        
        return allPaths;
    }
    
    // VARIATION 2: Check if a path exists with length <= threshold
    static bool pathExistsWithinThreshold(vector<vector<int>>& adj, int src, int dest, int threshold, int n) {
        // Find the shortest path
        vector<int> dist = shortestPath(adj, src, n);
        
        // Check if the destination is reachable and the path length is within the threshold
        return dist[dest] != INT_MAX && dist[dest] <= threshold;
    }
    
    // VARIATION 3: Shortest path avoiding certain vertices
    static vector<int> shortestPathAvoidingVertices(vector<vector<int>>& adj, int src, int dest, 
                                                   vector<int>& verticesToAvoid, int n) {
        // Mark vertices to avoid as visited
        vector<bool> visited(n, false);
        for (int v : verticesToAvoid) {
            visited[v] = true;
        }
        
        // Initialize distances and parents
        vector<int> dist(n, INT_MAX);
        vector<int> parent(n, -1);
        
        // Distance to source vertex is 0
        dist[src] = 0;
        
        // Create a queue for BFS
        queue<int> q;
        
        // Only add source to queue if it's not to be avoided
        if (!visited[src]) {
            q.push(src);
        }
        
        // BFS algorithm
        while (!q.empty()) {
            // Dequeue a vertex from queue
            int u = q.front();
            q.pop();
            
            // If we've reached the destination, we can stop
            if (u == dest) {
                break;
            }
            
            // Mark current vertex as visited
            visited[u] = true;
            
            // Get all adjacent vertices of the dequeued vertex u
            for (int v : adj[u]) {
                // If this adjacent node is not to be avoided and not yet visited
                if (!visited[v] && dist[v] == INT_MAX) {
                    // Update distance and parent for this adjacent node
                    dist[v] = dist[u] + 1;
                    parent[v] = u;
                    q.push(v);
                }
            }
        }
        
        // Reconstruct the path
        return reconstructPath(parent, src, dest);
    }
};

// Graph utility functions
class GraphUtils {
public:
    // Print a vector
    static void printVector(const vector<int>& vec) {
        for (int i = 0; i < vec.size(); i++) {
            cout << vec[i];
            if (i < vec.size() - 1) cout << " ";
        }
        cout << endl;
    }
    
    // Print a path
    static void printPath(const vector<int>& path) {
        if (path.empty()) {
            cout << "No path exists" << endl;
            return;
        }
        
        for (int i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i < path.size() - 1) cout << " -> ";
        }
        cout << endl;
    }
    
    // Print all paths
    static void printAllPaths(const vector<vector<int>>& paths) {
        if (paths.empty()) {
            cout << "No paths exist" << endl;
            return;
        }
        
        for (const auto& path : paths) {
            printPath(path);
        }
    }
    
    // Create an adjacency list from edge list
    static vector<vector<int>> createAdjList(int n, const vector<pair<int, int>>& edges) {
        vector<vector<int>> adj(n);
        for (const auto& [u, v] : edges) {
            adj[u].push_back(v);
            adj[v].push_back(u); // For undirected graph
        }
        return adj;
    }
};

// Test cases
int main() {
    cout << "=== SHORTEST PATH IN UNWEIGHTED GRAPH ===\n\n";
    
    // Test Case 1: Basic example
    cout << "Test Case 1: Basic example\n";
    vector<pair<int, int>> edges1 = {
        {0, 1}, {0, 3}, {1, 2}, {3, 4}, {3, 7}, {4, 5}, {4, 6}, {4, 7}, {5, 6}, {6, 7}
    };
    int n1 = 8;
    vector<vector<int>> adj1 = GraphUtils::createAdjList(n1, edges1);
    
    int src1 = 0;
    cout << "Source: " << src1 << endl;
    
    // Find shortest distances
    vector<int> dist1 = ShortestPathUnweighted::shortestPath(adj1, src1, n1);
    cout << "Shortest distances: ";
    GraphUtils::printVector(dist1);
    
    // Find shortest paths with parent information
    auto [dist1WithParent, parent1] = ShortestPathUnweighted::shortestPathWithParent(adj1, src1, n1);
    cout << "Shortest paths:\n";
    for (int i = 0; i < n1; i++) {
        cout << src1 << " to " << i << ": ";
        vector<int> path = ShortestPathUnweighted::reconstructPath(parent1, src1, i);
        GraphUtils::printPath(path);
    }
    
    // Test Case 2: Disconnected graph
    cout << "\nTest Case 2: Disconnected graph\n";
    vector<pair<int, int>> edges2 = {
        {0, 1}, {0, 2}, {1, 2}, {3, 4}, {5, 6}
    };
    int n2 = 7;
    vector<vector<int>> adj2 = GraphUtils::createAdjList(n2, edges2);
    
    int src2 = 0;
    cout << "Source: " << src2 << endl;
    
    // Find shortest distances
    vector<int> dist2 = ShortestPathUnweighted::shortestPath(adj2, src2, n2);
    cout << "Shortest distances: ";
    GraphUtils::printVector(dist2);
    
    // Test Case 3: Multiple shortest paths
    cout << "\nTest Case 3: Multiple shortest paths\n";
    vector<pair<int, int>> edges3 = {
        {0, 1}, {0, 2}, {1, 3}, {2, 3}, {3, 4}
    };
    int n3 = 5;
    vector<vector<int>> adj3 = GraphUtils::createAdjList(n3, edges3);
    
    int src3 = 0, dest3 = 4;
    cout << "Source: " << src3 << ", Destination: " << dest3 << endl;
    
    // Find all shortest paths
    vector<vector<int>> allPaths3 = ShortestPathUnweighted::allShortestPaths(adj3, src3, dest3, n3);
    cout << "All shortest paths from " << src3 << " to " << dest3 << ":\n";
    GraphUtils::printAllPaths(allPaths3);
    
    // Test Case 4: Path within threshold
    cout << "\nTest Case 4: Path within threshold\n";
    int threshold4 = 2;
    bool exists4 = ShortestPathUnweighted::pathExistsWithinThreshold(adj3, src3, dest3, threshold4, n3);
    cout << "Path from " << src3 << " to " << dest3 << " with length <= " << threshold4 << ": " 
         << (exists4 ? "Exists" : "Does not exist") << endl;
    
    // Test Case 5: Avoiding certain vertices
    cout << "\nTest Case 5: Avoiding certain vertices\n";
    vector<int> verticesToAvoid5 = {2};
    cout << "Vertices to avoid: ";
    GraphUtils::printVector(verticesToAvoid5);
    
    vector<int> avoidPath5 = ShortestPathUnweighted::shortestPathAvoidingVertices(adj3, src3, dest3, verticesToAvoid5, n3);
    cout << "Shortest path from " << src3 << " to " << dest3 << " avoiding specified vertices: ";
    GraphUtils::printPath(avoidPath5);
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. BFS vs DFS for Shortest Paths:
   - BFS guarantees the shortest path in unweighted graphs
   - DFS might not find the shortest path, but can be used for other path-finding problems
   - Both have O(V + E) time complexity, but BFS is preferred for shortest paths

2. Applications:
   - Social network friend connections (shortest chain of connections)
   - Network routing protocols
   - Web page navigation (minimum clicks to reach a destination)
   - Puzzle solving (minimum moves to reach a goal state)

3. Edge Cases:
   - Disconnected graph: Some nodes might be unreachable (INT_MAX distance)
   - Source and destination are the same: Distance is 0
   - Multiple shortest paths: BFS can be modified to find all paths of the same length

4. Optimizations:
   - Early termination: Stop BFS once the destination is reached
   - Bidirectional BFS: Start from both source and destination to meet in the middle
   - Avoiding revisiting nodes: Mark nodes as visited to prevent cycles

5. Extensions:
   - Finding the shortest path with constraints (avoiding certain nodes/edges)
   - Finding all shortest paths (not just one)
   - Checking if a path exists within a given threshold length

COMMON MISTAKES TO AVOID:
1. Not handling disconnected components (unreachable nodes)
2. Incorrectly implementing the visited array
3. Not tracking parent nodes for path reconstruction
4. Using DFS instead of BFS for shortest paths in unweighted graphs
5. Inefficient path reconstruction

RELATED PROBLEMS:
1. Word Ladder (minimum transformations from one word to another)
2. Knight's Shortest Path (minimum knight moves on a chessboard)
3. Shortest Path in Binary Matrix (minimum path in a grid)
4. Walls and Gates (fill distances from gates to rooms)
5. Snakes and Ladders (minimum dice rolls to reach the end)

REAL-WORLD APPLICATIONS:
1. Social Networks: Finding shortest connection between users
2. GPS Navigation: Finding shortest route in terms of road segments
3. Network Routing: Packet routing with minimal hops
4. Game AI: Finding shortest path to a target
5. Web Crawling: Minimum number of clicks between pages
*/
