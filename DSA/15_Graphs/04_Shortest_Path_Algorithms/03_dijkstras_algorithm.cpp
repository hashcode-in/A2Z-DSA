/*
PROBLEM: Dijkstra's Algorithm
DIFFICULTY: Hard
COMPANIES: Amazon, Google, Microsoft, Facebook, Uber
LEETCODE: Similar to https://leetcode.com/problems/network-delay-time/

PROBLEM STATEMENT:
Given a weighted graph and a source vertex 'src', find the shortest path from 'src'
to all other vertices in the graph. Unlike the DAG shortest path, Dijkstra's algorithm
works for graphs with cycles, but requires non-negative edge weights.

Example:
Input: Graph with vertices (0-5) and edges:
       0 -> 1 (weight 2)
       0 -> 2 (weight 4)
       1 -> 2 (weight 1)
       1 -> 3 (weight 7)
       2 -> 4 (weight 3)
       3 -> 5 (weight 1)
       4 -> 3 (weight 2)
       4 -> 5 (weight 5)
       Source = 0
Output: Shortest distances: [0, 2, 3, 8, 6, 9]

APPROACH & INTUITION:
Dijkstra's algorithm is a greedy algorithm that maintains a set of vertices whose
shortest distance from the source is already known. At each step, it selects the
vertex with the minimum distance from this set and relaxes all its outgoing edges.

The main steps are:
1. Initialize distances to all vertices as infinite except the source (which is 0)
2. Initialize a priority queue and add source vertex with distance 0
3. While the priority queue is not empty:
   a. Extract the vertex with minimum distance
   b. For each adjacent vertex, if the distance through the current vertex is smaller,
      update the distance and add to the priority queue

Dijkstra's algorithm uses a greedy approach and always selects the next vertex
with the minimum distance, ensuring optimality for graphs with non-negative weights.

TIME COMPLEXITY: O(E log V) where E is the number of edges and V is the number of vertices
SPACE COMPLEXITY: O(V) for the distance array and priority queue

SDE II INTERVIEW FOCUS:
- Understanding the greedy nature of Dijkstra's algorithm
- Implementation details using a priority queue
- Handling edge cases (disconnected components, negative weights)
- Optimizations for better performance
- Comparison with other shortest path algorithms

VARIATIONS:
1. Bidirectional Dijkstra's algorithm for finding shortest path between two vertices
2. Dijkstra's algorithm with path reconstruction
3. Multi-source Dijkstra's algorithm (find shortest paths from multiple sources)
*/

#include <bits/stdc++.h>
using namespace std;

class DijkstrasAlgorithm {
public:
    // Structure to represent a weighted edge
    struct Edge {
        int to;
        int weight;
        Edge(int t, int w) : to(t), weight(w) {}
    };
    
    // APPROACH 1: Basic Dijkstra's Algorithm using Priority Queue
    static vector<int> shortestPath(vector<vector<Edge>>& adj, int src, int n) {
        // Initialize distances to all vertices as infinite
        vector<int> dist(n, INT_MAX);
        
        // Distance to source vertex is 0
        dist[src] = 0;
        
        // Create a priority queue to store vertices that are being processed
        // Pair: (distance, vertex)
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        pq.push({0, src});
        
        // Process vertices in order of distance
        while (!pq.empty()) {
            // Extract the vertex with minimum distance
            int u = pq.top().second;
            int distU = pq.top().first;
            pq.pop();
            
            // Skip if this is an outdated entry (we found a shorter path already)
            if (distU > dist[u]) {
                continue;
            }
            
            // Process all neighbors of u
            for (const Edge& edge : adj[u]) {
                int v = edge.to;
                int weight = edge.weight;
                
                // If there is a shorter path to v through u
                if (dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
                    // Update distance of v
                    dist[v] = dist[u] + weight;
                    pq.push({dist[v], v});
                }
            }
        }
        
        return dist;
    }
    
    // APPROACH 2: Dijkstra's Algorithm with Path Reconstruction
    static pair<vector<int>, vector<int>> shortestPathWithParent(vector<vector<Edge>>& adj, int src, int n) {
        // Initialize distances to all vertices as infinite and parents as -1
        vector<int> dist(n, INT_MAX);
        vector<int> parent(n, -1);
        
        // Distance to source vertex is 0
        dist[src] = 0;
        
        // Create a priority queue to store vertices that are being processed
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        pq.push({0, src});
        
        // Process vertices in order of distance
        while (!pq.empty()) {
            // Extract the vertex with minimum distance
            int u = pq.top().second;
            int distU = pq.top().first;
            pq.pop();
            
            // Skip if this is an outdated entry
            if (distU > dist[u]) {
                continue;
            }
            
            // Process all neighbors of u
            for (const Edge& edge : adj[u]) {
                int v = edge.to;
                int weight = edge.weight;
                
                // If there is a shorter path to v through u
                if (dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
                    // Update distance and parent of v
                    dist[v] = dist[u] + weight;
                    parent[v] = u;
                    pq.push({dist[v], v});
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
    
    // VARIATION 1: Dijkstra's Algorithm using Set (alternative to Priority Queue)
    static vector<int> shortestPathUsingSet(vector<vector<Edge>>& adj, int src, int n) {
        // Initialize distances to all vertices as infinite
        vector<int> dist(n, INT_MAX);
        
        // Distance to source vertex is 0
        dist[src] = 0;
        
        // Create a set to store vertices that are being processed
        // Pair: (distance, vertex)
        set<pair<int, int>> s;
        s.insert({0, src});
        
        // Process vertices in order of distance
        while (!s.empty()) {
            // Extract the vertex with minimum distance
            int u = s.begin()->second;
            s.erase(s.begin());
            
            // Process all neighbors of u
            for (const Edge& edge : adj[u]) {
                int v = edge.to;
                int weight = edge.weight;
                
                // If there is a shorter path to v through u
                if (dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
                    // If v is already in the set, remove it
                    if (dist[v] != INT_MAX) {
                        s.erase({dist[v], v});
                    }
                    
                    // Update distance of v
                    dist[v] = dist[u] + weight;
                    s.insert({dist[v], v});
                }
            }
        }
        
        return dist;
    }
    
    // VARIATION 2: Bidirectional Dijkstra's Algorithm for single source-destination
    static int bidirectionalDijkstra(vector<vector<Edge>>& adj, vector<vector<Edge>>& revAdj, 
                                    int src, int dest, int n) {
        // If source and destination are the same
        if (src == dest) {
            return 0;
        }
        
        // Initialize forward and backward distances
        vector<int> distF(n, INT_MAX);
        vector<int> distB(n, INT_MAX);
        
        // Distance to source and destination are 0 in their respective directions
        distF[src] = 0;
        distB[dest] = 0;
        
        // Priority queues for forward and backward search
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pqF, pqB;
        pqF.push({0, src});
        pqB.push({0, dest});
        
        // Vertices visited in forward and backward search
        vector<bool> visitedF(n, false);
        vector<bool> visitedB(n, false);
        
        // Best distance found so far
        int bestDist = INT_MAX;
        
        // Bidirectional search
        while (!pqF.empty() && !pqB.empty()) {
            // Stop if both priority queues have minimum distances greater than bestDist
            if (pqF.top().first + pqB.top().first >= bestDist) {
                break;
            }
            
            // Forward search step
            int uF = pqF.top().second;
            int distUF = pqF.top().first;
            pqF.pop();
            
            // If this vertex has already been processed in forward search
            if (visitedF[uF]) {
                continue;
            }
            
            visitedF[uF] = true;
            
            // Process all neighbors of uF
            for (const Edge& edge : adj[uF]) {
                int v = edge.to;
                int weight = edge.weight;
                
                // If there is a shorter path to v through uF
                if (distF[uF] + weight < distF[v]) {
                    distF[v] = distF[uF] + weight;
                    pqF.push({distF[v], v});
                }
                
                // If v has been visited in backward search, update bestDist
                if (visitedB[v] && distF[uF] + weight + distB[v] < bestDist) {
                    bestDist = distF[uF] + weight + distB[v];
                }
            }
            
            // Backward search step
            int uB = pqB.top().second;
            int distUB = pqB.top().first;
            pqB.pop();
            
            // If this vertex has already been processed in backward search
            if (visitedB[uB]) {
                continue;
            }
            
            visitedB[uB] = true;
            
            // Process all neighbors of uB
            for (const Edge& edge : revAdj[uB]) {
                int v = edge.to;
                int weight = edge.weight;
                
                // If there is a shorter path to v through uB
                if (distB[uB] + weight < distB[v]) {
                    distB[v] = distB[uB] + weight;
                    pqB.push({distB[v], v});
                }
                
                // If v has been visited in forward search, update bestDist
                if (visitedF[v] && distF[v] + weight + distB[uB] < bestDist) {
                    bestDist = distF[v] + weight + distB[uB];
                }
            }
        }
        
        return bestDist == INT_MAX ? -1 : bestDist;
    }
    
    // VARIATION 3: Multi-source Dijkstra's Algorithm
    static vector<int> multiSourceShortestPath(vector<vector<Edge>>& adj, vector<int>& sources, int n) {
        // Initialize distances to all vertices as infinite
        vector<int> dist(n, INT_MAX);
        
        // Create a priority queue to store vertices that are being processed
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        
        // Add all source vertices to priority queue
        for (int src : sources) {
            dist[src] = 0;
            pq.push({0, src});
        }
        
        // Process vertices in order of distance
        while (!pq.empty()) {
            // Extract the vertex with minimum distance
            int u = pq.top().second;
            int distU = pq.top().first;
            pq.pop();
            
            // Skip if this is an outdated entry
            if (distU > dist[u]) {
                continue;
            }
            
            // Process all neighbors of u
            for (const Edge& edge : adj[u]) {
                int v = edge.to;
                int weight = edge.weight;
                
                // If there is a shorter path to v through u
                if (dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
                    // Update distance of v
                    dist[v] = dist[u] + weight;
                    pq.push({dist[v], v});
                }
            }
        }
        
        return dist;
    }
};

// Graph utility functions
class GraphUtils {
public:
    // Print a vector
    static void printVector(const vector<int>& vec) {
        for (int i = 0; i < vec.size(); i++) {
            if (vec[i] == INT_MAX) {
                cout << "INF";
            } else {
                cout << vec[i];
            }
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
    
    // Create an adjacency list from edge list
    static vector<vector<DijkstrasAlgorithm::Edge>> createAdjList(
        int n, const vector<tuple<int, int, int>>& edges) {
        vector<vector<DijkstrasAlgorithm::Edge>> adj(n);
        for (const auto& [u, v, w] : edges) {
            adj[u].push_back(DijkstrasAlgorithm::Edge(v, w));
        }
        return adj;
    }
    
    // Create a reversed adjacency list from edge list (for bidirectional Dijkstra)
    static vector<vector<DijkstrasAlgorithm::Edge>> createReverseAdjList(
        int n, const vector<tuple<int, int, int>>& edges) {
        vector<vector<DijkstrasAlgorithm::Edge>> revAdj(n);
        for (const auto& [u, v, w] : edges) {
            revAdj[v].push_back(DijkstrasAlgorithm::Edge(u, w));
        }
        return revAdj;
    }
};

// Test cases
int main() {
    cout << "=== DIJKSTRA'S ALGORITHM ===\n\n";
    
    // Test Case 1: Basic example
    cout << "Test Case 1: Basic example\n";
    vector<tuple<int, int, int>> edges1 = {
        {0, 1, 2}, {0, 2, 4}, {1, 2, 1}, {1, 3, 7},
        {2, 4, 3}, {3, 5, 1}, {4, 3, 2}, {4, 5, 5}
    };
    int n1 = 6;
    auto adj1 = GraphUtils::createAdjList(n1, edges1);
    
    int src1 = 0;
    cout << "Source: " << src1 << endl;
    
    // Find shortest distances using basic Dijkstra's algorithm
    vector<int> dist1 = DijkstrasAlgorithm::shortestPath(adj1, src1, n1);
    cout << "Shortest distances: ";
    GraphUtils::printVector(dist1);
    
    // Find shortest paths with parent information
    auto [dist1WithParent, parent1] = DijkstrasAlgorithm::shortestPathWithParent(adj1, src1, n1);
    cout << "Shortest paths:\n";
    for (int i = 0; i < n1; i++) {
        cout << src1 << " to " << i << ": ";
        vector<int> path = DijkstrasAlgorithm::reconstructPath(parent1, src1, i);
        GraphUtils::printPath(path);
    }
    
    // Test Case 2: Dijkstra's algorithm using Set
    cout << "\nTest Case 2: Dijkstra's algorithm using Set\n";
    vector<int> dist1Set = DijkstrasAlgorithm::shortestPathUsingSet(adj1, src1, n1);
    cout << "Shortest distances (using Set): ";
    GraphUtils::printVector(dist1Set);
    
    // Test Case 3: Bidirectional Dijkstra's algorithm
    cout << "\nTest Case 3: Bidirectional Dijkstra's algorithm\n";
    auto revAdj1 = GraphUtils::createReverseAdjList(n1, edges1);
    int dest1 = 5;
    cout << "Source: " << src1 << ", Destination: " << dest1 << endl;
    
    int shortestDist = DijkstrasAlgorithm::bidirectionalDijkstra(adj1, revAdj1, src1, dest1, n1);
    cout << "Shortest distance from " << src1 << " to " << dest1 << ": " 
         << (shortestDist == -1 ? "No path exists" : to_string(shortestDist)) << endl;
    
    // Test Case 4: Multi-source Dijkstra's algorithm
    cout << "\nTest Case 4: Multi-source Dijkstra's algorithm\n";
    vector<int> sources = {0, 3};
    cout << "Sources: ";
    for (int src : sources) {
        cout << src << " ";
    }
    cout << endl;
    
    vector<int> multiSrcDist = DijkstrasAlgorithm::multiSourceShortestPath(adj1, sources, n1);
    cout << "Shortest distances from multiple sources: ";
    GraphUtils::printVector(multiSrcDist);
    
    // Test Case 5: Graph with disconnected components
    cout << "\nTest Case 5: Graph with disconnected components\n";
    vector<tuple<int, int, int>> edges2 = {
        {0, 1, 3}, {1, 2, 2}, {2, 0, 1},  // Component 1
        {3, 4, 5}, {4, 5, 4}, {5, 3, 3}   // Component 2
    };
    int n2 = 6;
    auto adj2 = GraphUtils::createAdjList(n2, edges2);
    
    int src2 = 0;
    cout << "Source: " << src2 << endl;
    
    vector<int> dist2 = DijkstrasAlgorithm::shortestPath(adj2, src2, n2);
    cout << "Shortest distances: ";
    GraphUtils::printVector(dist2);
    
    // Test Case 6: Larger graph
    cout << "\nTest Case 6: Larger graph\n";
    vector<tuple<int, int, int>> edges3 = {
        {0, 1, 4}, {0, 7, 8}, {1, 2, 8}, {1, 7, 11},
        {2, 3, 7}, {2, 8, 2}, {2, 5, 4}, {3, 4, 9},
        {3, 5, 14}, {4, 5, 10}, {5, 6, 2}, {6, 7, 1},
        {6, 8, 6}, {7, 8, 7}
    };
    int n3 = 9;
    auto adj3 = GraphUtils::createAdjList(n3, edges3);
    
    int src3 = 0;
    cout << "Source: " << src3 << endl;
    
    vector<int> dist3 = DijkstrasAlgorithm::shortestPath(adj3, src3, n3);
    cout << "Shortest distances: ";
    GraphUtils::printVector(dist3);
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Dijkstra's Algorithm vs Other Shortest Path Algorithms:
   - Dijkstra's algorithm: O(E log V) time complexity, works for non-negative weights
   - Bellman-Ford algorithm: O(VE) time complexity, works with negative weights, detects negative cycles
   - Floyd-Warshall algorithm: O(V^3) time complexity, all-pairs shortest path
   - DAG shortest path: O(V + E) time complexity, works for DAGs with negative weights

2. Optimizations for Dijkstra's Algorithm:
   - Using a binary heap/priority queue: O(E log V) time complexity
   - Using a Fibonacci heap: O(E + V log V) time complexity
   - Early termination: If only interested in the shortest path to a specific destination
   - Bidirectional search: Significantly faster for finding a single source-destination path

3. Edge Cases:
   - Disconnected components: Unreachable vertices will have distance INT_MAX
   - Negative weights: Dijkstra's algorithm may not work correctly
   - Dense graphs: May be slower than other algorithms for specific cases

4. Applications:
   - Network routing protocols (e.g., OSPF)
   - GPS navigation systems
   - Social network shortest path finding
   - Transportation and logistics optimization
   - Computer network optimization

5. Variations and Extensions:
   - Bidirectional Dijkstra's algorithm
   - Multi-source Dijkstra's algorithm
   - Constrained shortest path problems (e.g., with time windows)
   - A* algorithm (an extension of Dijkstra's with heuristics)

COMMON MISTAKES TO AVOID:
1. Using Dijkstra's algorithm with negative weights
2. Not handling INT_MAX properly (potential overflow during relaxation)
3. Forgetting to check if the current distance is outdated in the priority queue
4. Inefficient implementation leading to O(V^2) time complexity
5. Not correctly updating the priority queue when a shorter path is found

RELATED PROBLEMS:
1. Network Delay Time (finding the time it takes for all nodes to receive a signal)
2. Path with Maximum Probability (finding the path with highest probability)
3. Cheapest Flights Within K Stops (finding the cheapest path with at most K stops)
4. Path with Minimum Effort (finding the path with minimum maximum absolute difference)
5. The Maze II (finding the shortest path in a maze)

REAL-WORLD APPLICATIONS:
1. GPS Navigation: Finding the shortest/fastest route between locations
2. Network Routing: Determining optimal paths for data packets
3. Games: Pathfinding for characters in video games
4. Logistics: Optimizing delivery routes
5. Social Networks: Finding the shortest connection between users
*/
