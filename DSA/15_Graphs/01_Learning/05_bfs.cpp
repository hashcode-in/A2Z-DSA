/*
PROBLEM: BFS (Breadth-First Search)
DIFFICULTY: Medium
COMPANIES: Google, Amazon, Microsoft, Facebook, Apple, Netflix, Uber
LEETCODE: N/A (Fundamental Algorithm)

PROBLEM STATEMENT:
Implement Breadth-First Search (BFS) traversal for graphs.
BFS explores nodes level by level, visiting all neighbors of a node before
moving to the next level. It uses a queue data structure.

Key Applications:
1. Shortest path in unweighted graphs
2. Level-order traversal
3. Connected components
4. Bipartite graph checking
5. Web crawling

APPROACH & INTUITION:
BFS uses a queue to maintain the order of exploration:
1. Start from a source node, mark it visited
2. Add source to queue
3. While queue is not empty:
   - Dequeue a node
   - Process the node
   - Add all unvisited neighbors to queue and mark them visited

TIME COMPLEXITY: O(V + E) where V = vertices, E = edges
SPACE COMPLEXITY: O(V) for visited array and queue

SDE II INTERVIEW FOCUS:
- Explain BFS vs DFS differences
- When to use BFS over DFS
- Implementation with different graph representations
- Applications in shortest path problems
- Handling disconnected graphs

VARIATIONS:
1. Multi-source BFS
2. BFS with level tracking
3. BFS for shortest path
4. BFS for bipartite checking
5. 0-1 BFS for weighted graphs
*/

#include <bits/stdc++.h>
using namespace std;

class BFS {
public:
    // 1. BASIC BFS IMPLEMENTATION
    // Standard BFS traversal from a given source
    static vector<int> bfsTraversal(vector<vector<int>>& adj, int start) {
        int n = adj.size();
        vector<bool> visited(n, false);
        vector<int> result;
        queue<int> q;
        
        // Start BFS from the given node
        visited[start] = true;
        q.push(start);
        
        while (!q.empty()) {
            int node = q.front();
            q.pop();
            result.push_back(node);
            
            // Visit all unvisited neighbors
            for (int neighbor : adj[node]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push(neighbor);
                }
            }
        }
        
        return result;
    }
    
    // 2. BFS FOR DISCONNECTED GRAPHS
    // Handle graphs with multiple connected components
    static vector<int> bfsComplete(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<bool> visited(n, false);
        vector<int> result;
        
        // BFS for each unvisited component
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                queue<int> q;
                visited[i] = true;
                q.push(i);
                
                while (!q.empty()) {
                    int node = q.front();
                    q.pop();
                    result.push_back(node);
                    
                    for (int neighbor : adj[node]) {
                        if (!visited[neighbor]) {
                            visited[neighbor] = true;
                            q.push(neighbor);
                        }
                    }
                }
            }
        }
        
        return result;
    }
    
    // 3. BFS WITH LEVEL TRACKING
    // Track the level/distance of each node from source
    static vector<pair<int, int>> bfsWithLevels(vector<vector<int>>& adj, int start) {
        int n = adj.size();
        vector<bool> visited(n, false);
        vector<pair<int, int>> result; // {node, level}
        queue<pair<int, int>> q; // {node, level}
        
        visited[start] = true;
        q.push({start, 0});
        
        while (!q.empty()) {
            auto [node, level] = q.front();
            q.pop();
            result.push_back({node, level});
            
            for (int neighbor : adj[node]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push({neighbor, level + 1});
                }
            }
        }
        
        return result;
    }
    
    // 4. SHORTEST PATH IN UNWEIGHTED GRAPH
    // Find shortest path between two nodes
    static vector<int> shortestPath(vector<vector<int>>& adj, int start, int end) {
        int n = adj.size();
        vector<bool> visited(n, false);
        vector<int> parent(n, -1);
        queue<int> q;
        
        visited[start] = true;
        q.push(start);
        
        while (!q.empty()) {
            int node = q.front();
            q.pop();
            
            if (node == end) {
                // Reconstruct path
                vector<int> path;
                int current = end;
                while (current != -1) {
                    path.push_back(current);
                    current = parent[current];
                }
                reverse(path.begin(), path.end());
                return path;
            }
            
            for (int neighbor : adj[node]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    parent[neighbor] = node;
                    q.push(neighbor);
                }
            }
        }
        
        return {}; // No path found
    }
    
    // 5. MULTI-SOURCE BFS
    // BFS from multiple sources simultaneously (useful for problems like rotten oranges)
    static vector<vector<int>> multiSourceBFS(vector<vector<int>>& grid, vector<pair<int, int>>& sources) {
        int m = grid.size(), n = grid[0].size();
        vector<vector<int>> distance(m, vector<int>(n, -1));
        queue<pair<int, int>> q;
        
        // Add all sources to queue
        for (auto [x, y] : sources) {
            distance[x][y] = 0;
            q.push({x, y});
        }
        
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
        
        while (!q.empty()) {
            auto [x, y] = q.front();
            q.pop();
            
            for (int i = 0; i < 4; i++) {
                int nx = x + dx[i];
                int ny = y + dy[i];
                
                if (nx >= 0 && nx < m && ny >= 0 && ny < n && 
                    grid[nx][ny] == 1 && distance[nx][ny] == -1) {
                    distance[nx][ny] = distance[x][y] + 1;
                    q.push({nx, ny});
                }
            }
        }
        
        return distance;
    }
    
    // 6. BFS FOR BIPARTITE GRAPH CHECKING
    // Check if graph can be colored with 2 colors
    static bool isBipartite(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<int> color(n, -1);
        
        for (int i = 0; i < n; i++) {
            if (color[i] == -1) {
                queue<int> q;
                color[i] = 0;
                q.push(i);
                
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
            }
        }
        
        return true;
    }
    
    // 7. BFS FOR CYCLE DETECTION IN UNDIRECTED GRAPH
    static bool hasCycle(vector<vector<int>>& adj) {
        int n = adj.size();
        vector<bool> visited(n, false);
        
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                queue<pair<int, int>> q; // {node, parent}
                visited[i] = true;
                q.push({i, -1});
                
                while (!q.empty()) {
                    auto [node, parent] = q.front();
                    q.pop();
                    
                    for (int neighbor : adj[node]) {
                        if (!visited[neighbor]) {
                            visited[neighbor] = true;
                            q.push({neighbor, node});
                        } else if (neighbor != parent) {
                            return true; // Cycle found
                        }
                    }
                }
            }
        }
        
        return false;
    }
    
    // 8. 0-1 BFS (for graphs with weights 0 and 1)
    // More efficient than Dijkstra for this special case
    static vector<int> bfs01(vector<vector<pair<int, int>>>& adj, int start) {
        int n = adj.size();
        vector<int> dist(n, INT_MAX);
        deque<int> dq;
        
        dist[start] = 0;
        dq.push_back(start);
        
        while (!dq.empty()) {
            int node = dq.front();
            dq.pop_front();
            
            for (auto [neighbor, weight] : adj[node]) {
                int newDist = dist[node] + weight;
                if (newDist < dist[neighbor]) {
                    dist[neighbor] = newDist;
                    if (weight == 0) {
                        dq.push_front(neighbor); // 0-weight edge
                    } else {
                        dq.push_back(neighbor);  // 1-weight edge
                    }
                }
            }
        }
        
        return dist;
    }
};

// Utility class for graph creation and testing
class GraphUtils {
public:
    static vector<vector<int>> createAdjList(int n, vector<pair<int, int>>& edges) {
        vector<vector<int>> adj(n);
        for (auto [u, v] : edges) {
            adj[u].push_back(v);
            adj[v].push_back(u); // Undirected graph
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
    
    static void printLevels(const vector<pair<int, int>>& levels) {
        cout << "BFS with levels:\n";
        for (auto [node, level] : levels) {
            cout << "Node " << node << " at level " << level << "\n";
        }
    }
};

// Comprehensive test cases and demonstrations
int main() {
    cout << "=== BFS ALGORITHM DEMONSTRATIONS ===\n\n";
    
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
    
    // 1. Basic BFS Traversal
    cout << "1. BASIC BFS TRAVERSAL:\n";
    vector<int> bfsResult = BFS::bfsTraversal(adj, 0);
    GraphUtils::printTraversal(bfsResult, "BFS from node 0");
    cout << "\n";
    
    // 2. BFS with Level Tracking
    cout << "2. BFS WITH LEVEL TRACKING:\n";
    vector<pair<int, int>> levels = BFS::bfsWithLevels(adj, 0);
    GraphUtils::printLevels(levels);
    cout << "\n";
    
    // 3. Shortest Path
    cout << "3. SHORTEST PATH:\n";
    vector<int> path = BFS::shortestPath(adj, 0, 5);
    cout << "Shortest path from 0 to 5: ";
    for (int node : path) {
        cout << node << " ";
    }
    cout << "\n\n";
    
    // 4. Bipartite Check
    cout << "4. BIPARTITE GRAPH CHECK:\n";
    bool bipartite = BFS::isBipartite(adj);
    cout << "Is graph bipartite? " << (bipartite ? "Yes" : "No") << "\n\n";
    
    // 5. Cycle Detection
    cout << "5. CYCLE DETECTION:\n";
    bool hasCycle = BFS::hasCycle(adj);
    cout << "Does graph have cycle? " << (hasCycle ? "Yes" : "No") << "\n\n";
    
    // 6. Disconnected Graph BFS
    cout << "6. DISCONNECTED GRAPH BFS:\n";
    vector<pair<int, int>> disconnectedEdges = {{0,1}, {2,3}, {4,5}};
    vector<vector<int>> disconnectedAdj = GraphUtils::createAdjList(6, disconnectedEdges);
    vector<int> completeTraversal = BFS::bfsComplete(disconnectedAdj);
    GraphUtils::printTraversal(completeTraversal, "Complete BFS traversal");
    cout << "\n";
    
    // 7. Multi-source BFS Example (Grid)
    cout << "7. MULTI-SOURCE BFS (Grid Example):\n";
    vector<vector<int>> grid = {
        {1, 1, 0, 1},
        {1, 0, 1, 1},
        {1, 1, 1, 0},
        {0, 1, 1, 1}
    };
    vector<pair<int, int>> sources = {{0, 0}, {2, 2}}; // Multiple sources
    vector<vector<int>> distances = BFS::multiSourceBFS(grid, sources);
    
    cout << "Distance matrix from sources:\n";
    for (int i = 0; i < distances.size(); i++) {
        for (int j = 0; j < distances[0].size(); j++) {
            cout << distances[i][j] << " ";
        }
        cout << "\n";
    }
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. BFS vs DFS Comparison:
   - BFS: Level-by-level, uses queue, finds shortest path in unweighted graphs
   - DFS: Goes deep first, uses stack/recursion, uses less memory for sparse graphs
   
2. When to use BFS:
   - Shortest path in unweighted graphs
   - Level-order processing
   - Finding connected components
   - Bipartite graph checking
   - Web crawling (breadth-first exploration)

3. Time and Space Complexity:
   - Time: O(V + E) for adjacency list, O(V²) for adjacency matrix
   - Space: O(V) for queue and visited array
   - Queue can grow up to O(V) in worst case

4. Implementation Variations:
   - Single source vs multi-source
   - With/without level tracking
   - Path reconstruction
   - Early termination conditions

COMMON MISTAKES TO AVOID:
1. Forgetting to mark nodes as visited when adding to queue
2. Not handling disconnected graphs
3. Incorrect path reconstruction
4. Using DFS when BFS is needed for shortest path
5. Not considering edge cases (empty graph, single node)

RELATED PROBLEMS:
1. Number of Islands (Multi-source BFS)
2. Rotten Oranges (Multi-source BFS with time)
3. Word Ladder (BFS for shortest transformation)
4. Binary Tree Level Order Traversal
5. Shortest Path in Binary Matrix

REAL-WORLD APPLICATIONS:
1. Social Network Analysis (degrees of separation)
2. Web Crawling (breadth-first exploration)
3. GPS Navigation (shortest path)
4. Network Broadcasting
5. Puzzle Solving (shortest solution)
6. Recommendation Systems (similar items at same level)
*/
