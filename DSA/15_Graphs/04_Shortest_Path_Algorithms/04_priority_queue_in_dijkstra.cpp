/*
PROBLEM: Why Priority Queue is used in Dijkstra's Algorithm
DIFFICULTY: Medium
COMPANIES: Amazon, Google, Microsoft, Uber
LEETCODE: Related to implementation details of https://leetcode.com/problems/network-delay-time/

PROBLEM STATEMENT:
Understand why a priority queue is an essential data structure for efficient implementation of Dijkstra's algorithm.
This problem explores different implementations of Dijkstra's algorithm and compares their time complexities.

APPROACH & INTUITION:
Dijkstra's algorithm can be implemented in several ways:
1. Using an array to find the vertex with minimum distance - O(V²) time complexity
2. Using a binary heap (priority queue) - O(E log V) time complexity
3. Using a Fibonacci heap - O(E + V log V) time complexity

The choice of data structure significantly impacts the algorithm's performance, especially for large graphs.
This implementation demonstrates and compares these approaches.

TIME COMPLEXITY ANALYSIS:
- Array implementation: O(V²) where V is the number of vertices
- Binary Heap (Priority Queue): O(E log V) where E is the number of edges and V is the number of vertices
- Fibonacci Heap: O(E + V log V) - not implemented here as it's complex and rarely used in practice

SPACE COMPLEXITY: O(V) for all implementations to store distances and visited arrays

SDE II INTERVIEW FOCUS:
- Understanding the trade-offs between different implementations of Dijkstra's algorithm
- Analyzing time complexity based on the data structure used
- Knowing when to use which implementation based on graph characteristics
- Optimization techniques for Dijkstra's algorithm

VARIATIONS:
1. Standard array-based implementation
2. Priority Queue (Binary Heap) implementation
3. Set-based implementation (similar to priority queue but with easier removal of outdated entries)
*/

#include <bits/stdc++.h>
using namespace std;

class DijkstraPriorityQueue {
public:
    // Structure to represent a weighted edge
    struct Edge {
        int to;
        int weight;
        Edge(int t, int w) : to(t), weight(w) {}
    };
    
    // IMPLEMENTATION 1: Array-based Dijkstra's Algorithm - O(V²)
    static vector<int> dijkstraArray(vector<vector<Edge>>& adj, int src, int n) {
        // Initialize distances to all vertices as infinite
        vector<int> dist(n, INT_MAX);
        
        // Distance to source vertex is 0
        dist[src] = 0;
        
        // To keep track of vertices included in shortest path tree
        vector<bool> visited(n, false);
        
        // Find shortest path for all vertices
        for (int count = 0; count < n - 1; count++) {
            // Pick the minimum distance vertex from the set of vertices not yet processed
            int u = minDistance(dist, visited, n);
            
            // Mark the picked vertex as processed
            visited[u] = true;
            
            // Update dist value of the adjacent vertices of the picked vertex
            for (const Edge& edge : adj[u]) {
                int v = edge.to;
                int weight = edge.weight;
                
                // Update dist[v] only if it's not visited, there is an edge from u to v,
                // and total weight of path from src to v through u is smaller than current value of dist[v]
                if (!visited[v] && dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                }
            }
        }
        
        return dist;
    }
    
    // Helper function to find the vertex with minimum distance value
    static int minDistance(vector<int>& dist, vector<bool>& visited, int n) {
        // Initialize min value
        int min = INT_MAX, min_index = -1;
        
        for (int v = 0; v < n; v++) {
            if (!visited[v] && dist[v] <= min) {
                min = dist[v];
                min_index = v;
            }
        }
        
        return min_index;
    }
    
    // IMPLEMENTATION 2: Priority Queue-based Dijkstra's Algorithm - O(E log V)
    static vector<int> dijkstraPQ(vector<vector<Edge>>& adj, int src, int n) {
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
    
    // IMPLEMENTATION 3: Set-based Dijkstra's Algorithm - O(E log V) with easier updates
    static vector<int> dijkstraSet(vector<vector<Edge>>& adj, int src, int n) {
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
    
    // Function to measure execution time of each implementation
    static void compareImplementations(vector<vector<Edge>>& adj, int src, int n) {
        cout << "Comparing Dijkstra's Algorithm Implementations:\n";
        
        // Measure time for array-based implementation
        auto start1 = chrono::high_resolution_clock::now();
        vector<int> dist1 = dijkstraArray(adj, src, n);
        auto end1 = chrono::high_resolution_clock::now();
        chrono::duration<double, milli> time1 = end1 - start1;
        
        // Measure time for priority queue-based implementation
        auto start2 = chrono::high_resolution_clock::now();
        vector<int> dist2 = dijkstraPQ(adj, src, n);
        auto end2 = chrono::high_resolution_clock::now();
        chrono::duration<double, milli> time2 = end2 - start2;
        
        // Measure time for set-based implementation
        auto start3 = chrono::high_resolution_clock::now();
        vector<int> dist3 = dijkstraSet(adj, src, n);
        auto end3 = chrono::high_resolution_clock::now();
        chrono::duration<double, milli> time3 = end3 - start3;
        
        // Print results
        cout << "Array-based:      " << time1.count() << " ms\n";
        cout << "Priority Queue:   " << time2.count() << " ms\n";
        cout << "Set-based:        " << time3.count() << " ms\n";
        
        // Verify that all implementations produce the same result
        bool resultsMatch = true;
        for (int i = 0; i < n; i++) {
            if (dist1[i] != dist2[i] || dist2[i] != dist3[i]) {
                resultsMatch = false;
                break;
            }
        }
        
        cout << "All implementations produce the same result: " 
             << (resultsMatch ? "Yes" : "No") << endl;
    }
};

// Graph utility functions
class GraphUtils {
public:
    // Create an adjacency list from edge list
    static vector<vector<DijkstraPriorityQueue::Edge>> createAdjList(
        int n, const vector<tuple<int, int, int>>& edges) {
        vector<vector<DijkstraPriorityQueue::Edge>> adj(n);
        for (const auto& [u, v, w] : edges) {
            adj[u].push_back(DijkstraPriorityQueue::Edge(v, w));
        }
        return adj;
    }
    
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
    
    // Generate a random graph with specified parameters
    static vector<vector<DijkstraPriorityQueue::Edge>> generateRandomGraph(int n, int density) {
        vector<vector<DijkstraPriorityQueue::Edge>> adj(n);
        random_device rd;
        mt19937 gen(rd());
        uniform_int_distribution<> dis(1, 100); // Weight between 1 and 100
        
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (i != j && dis(gen) % 100 < density) {
                    adj[i].push_back(DijkstraPriorityQueue::Edge(j, dis(gen)));
                }
            }
        }
        
        return adj;
    }
};

// Test cases
int main() {
    cout << "=== WHY PRIORITY QUEUE IN DIJKSTRA'S ALGORITHM ===\n\n";
    
    // Test Case 1: Basic example
    cout << "Test Case 1: Basic example\n";
    vector<tuple<int, int, int>> edges1 = {
        {0, 1, 4}, {0, 7, 8}, {1, 2, 8}, {1, 7, 11},
        {2, 3, 7}, {2, 8, 2}, {2, 5, 4}, {3, 4, 9},
        {3, 5, 14}, {4, 5, 10}, {5, 6, 2}, {6, 7, 1},
        {6, 8, 6}, {7, 8, 7}
    };
    int n1 = 9;
    auto adj1 = GraphUtils::createAdjList(n1, edges1);
    
    int src1 = 0;
    cout << "Source: " << src1 << endl;
    
    // Compare implementations for small graph
    DijkstraPriorityQueue::compareImplementations(adj1, src1, n1);
    
    // Test Case 2: Performance comparison for medium graph
    cout << "\nTest Case 2: Performance comparison for medium graph\n";
    int n2 = 100;
    int density2 = 20; // 20% density
    auto adj2 = GraphUtils::generateRandomGraph(n2, density2);
    
    cout << "Graph size: " << n2 << " vertices, ~" << (n2 * n2 * density2) / 100 << " edges\n";
    DijkstraPriorityQueue::compareImplementations(adj2, 0, n2);
    
    // Test Case 3: Performance comparison for large graph
    cout << "\nTest Case 3: Performance comparison for large graph\n";
    int n3 = 1000;
    int density3 = 5; // 5% density
    auto adj3 = GraphUtils::generateRandomGraph(n3, density3);
    
    cout << "Graph size: " << n3 << " vertices, ~" << (n3 * n3 * density3) / 100 << " edges\n";
    DijkstraPriorityQueue::compareImplementations(adj3, 0, n3);
    
    // Summary of time complexity
    cout << "\nTime Complexity Summary:\n";
    cout << "1. Array-based:     O(V²)\n";
    cout << "2. Priority Queue:  O(E log V)\n";
    cout << "3. Set-based:       O(E log V)\n";
    
    cout << "\nWhy Priority Queue is Preferred:\n";
    cout << "- For sparse graphs (E ≈ V), the priority queue implementation is more efficient: O(V log V) vs O(V²)\n";
    cout << "- Only for very dense graphs (E ≈ V²) might the array implementation be competitive\n";
    cout << "- The priority queue automatically gives us the vertex with minimum distance in O(log V) time\n";
    cout << "- Modern practical implementations use priority queues or similar data structures for better performance\n";
    
    cout << "\nAdvantages of Different Implementations:\n";
    cout << "1. Array-based:\n";
    cout << "   - Simpler to implement\n";
    cout << "   - No extra data structure needed\n";
    cout << "   - Better for dense graphs where E ≈ V²\n";
    
    cout << "\n2. Priority Queue:\n";
    cout << "   - Much faster for sparse graphs\n";
    cout << "   - Automatically gives minimum distance vertex\n";
    cout << "   - Standard library implementation available\n";
    
    cout << "\n3. Set-based:\n";
    cout << "   - Easier to update entries (no duplicate entries)\n";
    cout << "   - Cleaner code for decreasing keys\n";
    cout << "   - Similar performance to priority queue\n";
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Time Complexity Analysis:
   - Array implementation: O(V²) for V vertices
   - Priority Queue implementation: O(E log V) for E edges and V vertices
   - Set implementation: O(E log V) similar to priority queue

2. When to Use Each Implementation:
   - Array: When the graph is very dense (E ≈ V²) or the number of vertices is small
   - Priority Queue: When the graph is sparse (E << V²), which is common in real-world scenarios
   - Set: Similar to priority queue but with cleaner code for decreasing keys

3. Optimization Techniques:
   - Early termination: Stop when the destination is reached
   - Avoiding duplicate entries in the priority queue
   - Using a decrease-key operation if the data structure supports it
   - Bidirectional search for single source-destination queries

4. Common Mistakes:
   - Not checking for outdated entries in the priority queue
   - Failing to handle INT_MAX properly (potential overflow)
   - Using inefficient priority queue operations
   - Not considering the graph's characteristics when choosing an implementation

5. Real-world Considerations:
   - Most practical implementations use priority queues
   - Fibonacci heaps offer better theoretical performance but are complex to implement
   - Many graph libraries use optimized implementations based on priority queues
   - The choice of implementation can significantly impact performance for large graphs

RELATED CONCEPTS:
1. Heap data structure and its operations
2. Set data structure and its operations
3. Lazy deletion in priority queues
4. Decrease-key operation and its implementation
5. The trade-off between time and space complexity in graph algorithms
*/
