/*
PROBLEM: Network Delay Time
DIFFICULTY: Medium
COMPANIES: Amazon, Google, Microsoft, Facebook
LEETCODE: https://leetcode.com/problems/network-delay-time/

PROBLEM STATEMENT:
You are given a network of n nodes, labeled from 1 to n. You are also given times, a list of travel times as directed edges times[i] = (u_i, v_i, w_i), where u_i is the source node, v_i is the target node, and w_i is the time it takes for a signal to travel from source to target.

We will send a signal from a given node k. Return the minimum time it takes for all the n nodes to receive the signal. If it is impossible for all the n nodes to receive the signal, return -1.

Example:
Input: times = [[2,1,1],[2,3,1],[3,4,1]], n = 4, k = 2
Output: 2
Explanation: Starting from node 2, it takes 1 time unit to reach node 1 and node 3, and 2 time units to reach node 4 (through node 3).

APPROACH & INTUITION:
This problem is essentially finding the shortest paths from a single source node to all other nodes, where the "time" is the sum of weights along the path. 

We can use Dijkstra's algorithm to find the shortest paths from the source node to all other nodes:
1. Initialize distances to all nodes as infinity except the source node (which is 0)
2. Use a priority queue to select the node with the minimum current distance
3. For each adjacent node, update its distance if a shorter path is found
4. The result is the maximum distance among all nodes (since we want all nodes to receive the signal)

Alternatively, we could use the Bellman-Ford algorithm or even a simple BFS if all edge weights are the same.

TIME COMPLEXITY: O(E log V) for Dijkstra's algorithm, where E is the number of edges and V is the number of vertices
SPACE COMPLEXITY: O(V + E) for the priority queue and adjacency list

SDE II INTERVIEW FOCUS:
- Understanding that this is a variant of the single-source shortest path problem
- Implementing Dijkstra's algorithm efficiently
- Handling edge cases (disconnected components, unreachable nodes)
- Interpreting the problem correctly (the answer is the max distance, not the sum)

VARIATIONS:
1. Find the minimum number of relay stations needed
2. Find all paths that achieve the minimum delay time
3. Handle dynamic edge weights that change over time
*/

#include <bits/stdc++.h>
using namespace std;

class NetworkDelayTime {
public:
    // APPROACH 1: Dijkstra's Algorithm
    static int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        // Create adjacency list: [to, time]
        vector<vector<pair<int, int>>> adj(n + 1); // 1-indexed nodes
        for (const auto& time : times) {
            int from = time[0];
            int to = time[1];
            int weight = time[2];
            adj[from].push_back({to, weight});
        }
        
        // Initialize distances to all nodes as infinity
        vector<int> dist(n + 1, INT_MAX);
        dist[k] = 0; // Source node
        
        // Priority queue for Dijkstra's: (distance, node)
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
        pq.push({0, k});
        
        // Dijkstra's algorithm
        while (!pq.empty()) {
            auto [time, node] = pq.top();
            pq.pop();
            
            // Skip if this is an outdated entry
            if (time > dist[node]) {
                continue;
            }
            
            // Process all neighbors
            for (const auto& [neighbor, weight] : adj[node]) {
                // If there is a shorter path to neighbor
                if (dist[node] + weight < dist[neighbor]) {
                    dist[neighbor] = dist[node] + weight;
                    pq.push({dist[neighbor], neighbor});
                }
            }
        }
        
        // Find the maximum distance (time for all nodes to receive the signal)
        int maxDist = 0;
        for (int i = 1; i <= n; i++) {
            if (dist[i] == INT_MAX) {
                return -1; // Some node is unreachable
            }
            maxDist = max(maxDist, dist[i]);
        }
        
        return maxDist;
    }
    
    // APPROACH 2: Bellman-Ford Algorithm
    static int networkDelayTimeBellmanFord(vector<vector<int>>& times, int n, int k) {
        // Initialize distances to all nodes as infinity
        vector<int> dist(n + 1, INT_MAX);
        dist[k] = 0; // Source node
        
        // Relax all edges n-1 times
        for (int i = 0; i < n - 1; i++) {
            for (const auto& time : times) {
                int from = time[0];
                int to = time[1];
                int weight = time[2];
                
                if (dist[from] != INT_MAX && dist[from] + weight < dist[to]) {
                    dist[to] = dist[from] + weight;
                }
            }
        }
        
        // Find the maximum distance
        int maxDist = 0;
        for (int i = 1; i <= n; i++) {
            if (dist[i] == INT_MAX) {
                return -1; // Some node is unreachable
            }
            maxDist = max(maxDist, dist[i]);
        }
        
        return maxDist;
    }
    
    // APPROACH 3: BFS for Unweighted Graph or Equal Weights
    static int networkDelayTimeBFS(vector<vector<int>>& times, int n, int k) {
        // Check if all weights are the same
        int weight = times[0][2];
        for (const auto& time : times) {
            if (time[2] != weight) {
                return -1; // Not all weights are the same, BFS is not suitable
            }
        }
        
        // Create adjacency list
        vector<vector<int>> adj(n + 1);
        for (const auto& time : times) {
            int from = time[0];
            int to = time[1];
            adj[from].push_back(to);
        }
        
        // Initialize visited array
        vector<bool> visited(n + 1, false);
        visited[k] = true;
        
        // Queue for BFS: (node, distance)
        queue<pair<int, int>> q;
        q.push({k, 0});
        
        int maxDist = 0;
        int visitedCount = 0;
        
        // BFS
        while (!q.empty()) {
            auto [node, dist] = q.front();
            q.pop();
            visitedCount++;
            maxDist = max(maxDist, dist);
            
            // Process all neighbors
            for (int neighbor : adj[node]) {
                if (!visited[neighbor]) {
                    visited[neighbor] = true;
                    q.push({neighbor, dist + weight});
                }
            }
        }
        
        // Check if all nodes were reached
        return visitedCount == n ? maxDist : -1;
    }
    
    // VARIATION 1: Find the minimum number of relay stations needed
    static int minRelayStations(vector<vector<int>>& times, int n, int k, int maxDelay) {
        // Create adjacency list: [to, time]
        vector<vector<pair<int, int>>> adj(n + 1);
        for (const auto& time : times) {
            int from = time[0];
            int to = time[1];
            int weight = time[2];
            adj[from].push_back({to, weight});
        }
        
        // Initialize distances and relay counts to all nodes as infinity
        vector<int> dist(n + 1, INT_MAX);
        vector<int> relays(n + 1, INT_MAX);
        dist[k] = 0;
        relays[k] = 0;
        
        // Priority queue for Dijkstra's: (distance, node)
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
        pq.push({0, k});
        
        // Dijkstra's algorithm
        while (!pq.empty()) {
            auto [time, node] = pq.top();
            pq.pop();
            
            // Skip if this is an outdated entry
            if (time > dist[node]) {
                continue;
            }
            
            // Process all neighbors
            for (const auto& [neighbor, weight] : adj[node]) {
                // If the direct path is within maxDelay, no relay needed
                if (dist[node] + weight <= maxDelay) {
                    if (dist[node] + weight < dist[neighbor] || 
                        (dist[node] + weight == dist[neighbor] && relays[node] < relays[neighbor])) {
                        dist[neighbor] = dist[node] + weight;
                        relays[neighbor] = relays[node];
                        pq.push({dist[neighbor], neighbor});
                    }
                }
                // If direct path exceeds maxDelay, add a relay station
                else {
                    // With a relay, the time becomes just the weight (direct from relay)
                    if (weight < dist[neighbor] || 
                        (weight == dist[neighbor] && relays[node] + 1 < relays[neighbor])) {
                        dist[neighbor] = weight;
                        relays[neighbor] = relays[node] + 1;
                        pq.push({dist[neighbor], neighbor});
                    }
                }
            }
        }
        
        // Calculate the total number of relay stations needed
        int totalRelays = 0;
        for (int i = 1; i <= n; i++) {
            if (relays[i] == INT_MAX) {
                return -1; // Some node is unreachable
            }
            totalRelays += relays[i];
        }
        
        return totalRelays;
    }
    
    // VARIATION 2: Find all paths that achieve the minimum delay time
    static vector<vector<int>> allMinDelayPaths(vector<vector<int>>& times, int n, int k) {
        // First find the minimum delay time using Dijkstra's algorithm
        int minDelay = networkDelayTime(times, n, k);
        
        if (minDelay == -1) {
            return {}; // No valid paths
        }
        
        // Create adjacency list: [to, time]
        vector<vector<pair<int, int>>> adj(n + 1);
        for (const auto& time : times) {
            int from = time[0];
            int to = time[1];
            int weight = time[2];
            adj[from].push_back({to, weight});
        }
        
        // Initialize distances to all nodes
        vector<int> dist(n + 1, INT_MAX);
        dist[k] = 0;
        
        // Run Dijkstra's to get exact distances
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
        pq.push({0, k});
        
        while (!pq.empty()) {
            auto [time, node] = pq.top();
            pq.pop();
            
            if (time > dist[node]) {
                continue;
            }
            
            for (const auto& [neighbor, weight] : adj[node]) {
                if (dist[node] + weight < dist[neighbor]) {
                    dist[neighbor] = dist[node] + weight;
                    pq.push({dist[neighbor], neighbor});
                }
            }
        }
        
        // Find node with maximum distance (the bottleneck)
        int maxDistNode = 1;
        for (int i = 2; i <= n; i++) {
            if (dist[i] > dist[maxDistNode]) {
                maxDistNode = i;
            }
        }
        
        // Find all paths from source to bottleneck node that have exactly the minimum delay
        vector<vector<int>> result;
        vector<int> path = {k};
        dfs(adj, k, maxDistNode, dist[maxDistNode], dist, path, result);
        
        return result;
    }
    
    static void dfs(vector<vector<pair<int, int>>>& adj, int node, int target, int remainingTime, 
                   vector<int>& dist, vector<int>& path, vector<vector<int>>& result) {
        // If we reached the target
        if (node == target && remainingTime == 0) {
            result.push_back(path);
            return;
        }
        
        // If no time left or we can't reach the target from here
        if (remainingTime < 0 || remainingTime < dist[node]) {
            return;
        }
        
        // Try all neighbors
        for (const auto& [neighbor, weight] : adj[node]) {
            // Only consider neighbors that are on a shortest path to target
            if (dist[node] + weight == dist[neighbor] && dist[neighbor] + remainingTime - weight == dist[target]) {
                path.push_back(neighbor);
                dfs(adj, neighbor, target, remainingTime - weight, dist, path, result);
                path.pop_back(); // Backtrack
            }
        }
    }
    
    // VARIATION 3: Handle dynamic edge weights that change over time
    static vector<int> dynamicNetworkDelayTime(vector<vector<int>>& times, int n, int k, 
                                              vector<vector<int>>& weightChanges) {
        // Create adjacency list: [to, time]
        vector<vector<pair<int, int>>> adj(n + 1);
        for (const auto& time : times) {
            int from = time[0];
            int to = time[1];
            int weight = time[2];
            adj[from].push_back({to, weight});
        }
        
        // Vector to store results after each weight change
        vector<int> results;
        
        // Process each weight change
        for (const auto& change : weightChanges) {
            int from = change[0];
            int to = change[1];
            int newWeight = change[2];
            
            // Update the weight in the adjacency list
            for (auto& [neighbor, weight] : adj[from]) {
                if (neighbor == to) {
                    weight = newWeight;
                    break;
                }
            }
            
            // Recalculate the network delay time
            results.push_back(networkDelayTimeWithAdjList(adj, n, k));
        }
        
        return results;
    }
    
    static int networkDelayTimeWithAdjList(vector<vector<pair<int, int>>>& adj, int n, int k) {
        // Initialize distances to all nodes as infinity
        vector<int> dist(n + 1, INT_MAX);
        dist[k] = 0;
        
        // Priority queue for Dijkstra's: (distance, node)
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
        pq.push({0, k});
        
        // Dijkstra's algorithm
        while (!pq.empty()) {
            auto [time, node] = pq.top();
            pq.pop();
            
            if (time > dist[node]) {
                continue;
            }
            
            for (const auto& [neighbor, weight] : adj[node]) {
                if (dist[node] + weight < dist[neighbor]) {
                    dist[neighbor] = dist[node] + weight;
                    pq.push({dist[neighbor], neighbor});
                }
            }
        }
        
        // Find the maximum distance
        int maxDist = 0;
        for (int i = 1; i <= n; i++) {
            if (dist[i] == INT_MAX) {
                return -1; // Some node is unreachable
            }
            maxDist = max(maxDist, dist[i]);
        }
        
        return maxDist;
    }
};

// Test cases
int main() {
    cout << "=== NETWORK DELAY TIME ===\n\n";
    
    // Test Case 1: Basic example
    cout << "Test Case 1: Basic example\n";
    vector<vector<int>> times1 = {
        {2, 1, 1}, {2, 3, 1}, {3, 4, 1}
    };
    int n1 = 4, k1 = 2;
    
    cout << "Network:\n";
    for (const auto& time : times1) {
        cout << time[0] << " -> " << time[1] << " (time: " << time[2] << ")\n";
    }
    cout << "Nodes: " << n1 << ", Source: " << k1 << endl;
    
    // Find minimum time using different approaches
    int delay1_dijkstra = NetworkDelayTime::networkDelayTime(times1, n1, k1);
    cout << "Minimum time (Dijkstra): " << delay1_dijkstra << endl;
    
    int delay1_bellman = NetworkDelayTime::networkDelayTimeBellmanFord(times1, n1, k1);
    cout << "Minimum time (Bellman-Ford): " << delay1_bellman << endl;
    
    // For this example, all weights are equal, so BFS is applicable
    int delay1_bfs = NetworkDelayTime::networkDelayTimeBFS(times1, n1, k1);
    cout << "Minimum time (BFS): " << delay1_bfs << endl;
    
    // Test Case 2: Unreachable node
    cout << "\nTest Case 2: Unreachable node\n";
    vector<vector<int>> times2 = {
        {2, 1, 1}, {2, 3, 1}
    };
    int n2 = 4, k2 = 2;
    
    cout << "Network:\n";
    for (const auto& time : times2) {
        cout << time[0] << " -> " << time[1] << " (time: " << time[2] << ")\n";
    }
    cout << "Nodes: " << n2 << ", Source: " << k2 << endl;
    
    int delay2 = NetworkDelayTime::networkDelayTime(times2, n2, k2);
    cout << "Minimum time: " << (delay2 == -1 ? "Not possible (some nodes unreachable)" : to_string(delay2)) << endl;
    
    // Test Case 3: Different edge weights
    cout << "\nTest Case 3: Different edge weights\n";
    vector<vector<int>> times3 = {
        {1, 2, 1}, {2, 3, 2}, {1, 3, 4}
    };
    int n3 = 3, k3 = 1;
    
    cout << "Network:\n";
    for (const auto& time : times3) {
        cout << time[0] << " -> " << time[1] << " (time: " << time[2] << ")\n";
    }
    cout << "Nodes: " << n3 << ", Source: " << k3 << endl;
    
    int delay3 = NetworkDelayTime::networkDelayTime(times3, n3, k3);
    cout << "Minimum time: " << delay3 << endl;
    
    // Test Case 4: Minimum relay stations
    cout << "\nTest Case 4: Minimum relay stations\n";
    vector<vector<int>> times4 = {
        {1, 2, 5}, {1, 3, 10}, {2, 3, 3}
    };
    int n4 = 3, k4 = 1, maxDelay4 = 4;
    
    cout << "Network:\n";
    for (const auto& time : times4) {
        cout << time[0] << " -> " << time[1] << " (time: " << time[2] << ")\n";
    }
    cout << "Nodes: " << n4 << ", Source: " << k4 << ", Max Delay: " << maxDelay4 << endl;
    
    int relays4 = NetworkDelayTime::minRelayStations(times4, n4, k4, maxDelay4);
    cout << "Minimum relay stations needed: " << (relays4 == -1 ? "Not possible" : to_string(relays4)) << endl;
    
    // Test Case 5: All minimum delay paths
    cout << "\nTest Case 5: All minimum delay paths\n";
    vector<vector<int>> times5 = {
        {1, 2, 1}, {1, 3, 1}, {2, 4, 1}, {3, 4, 1}
    };
    int n5 = 4, k5 = 1;
    
    cout << "Network:\n";
    for (const auto& time : times5) {
        cout << time[0] << " -> " << time[1] << " (time: " << time[2] << ")\n";
    }
    cout << "Nodes: " << n5 << ", Source: " << k5 << endl;
    
    vector<vector<int>> paths5 = NetworkDelayTime::allMinDelayPaths(times5, n5, k5);
    cout << "All minimum delay paths (" << paths5.size() << " paths):\n";
    for (const auto& path : paths5) {
        for (size_t i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i < path.size() - 1) cout << " -> ";
        }
        cout << endl;
    }
    
    // Test Case 6: Dynamic edge weights
    cout << "\nTest Case 6: Dynamic edge weights\n";
    vector<vector<int>> times6 = {
        {1, 2, 1}, {1, 3, 3}, {2, 3, 1}
    };
    int n6 = 3, k6 = 1;
    
    vector<vector<int>> weightChanges6 = {
        {1, 2, 4}, // Change weight of edge 1->2 to 4
        {2, 3, 5}  // Change weight of edge 2->3 to 5
    };
    
    cout << "Initial Network:\n";
    for (const auto& time : times6) {
        cout << time[0] << " -> " << time[1] << " (time: " << time[2] << ")\n";
    }
    cout << "Nodes: " << n6 << ", Source: " << k6 << endl;
    
    cout << "Weight Changes:\n";
    for (size_t i = 0; i < weightChanges6.size(); i++) {
        cout << "Change " << (i + 1) << ": Edge " << weightChanges6[i][0] << "->" << weightChanges6[i][1]
             << " weight to " << weightChanges6[i][2] << endl;
    }
    
    vector<int> dynamicResults = NetworkDelayTime::dynamicNetworkDelayTime(times6, n6, k6, weightChanges6);
    cout << "Network delay after each change: ";
    for (int result : dynamicResults) {
        cout << (result == -1 ? "Not possible" : to_string(result)) << " ";
    }
    cout << endl;
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Algorithm Selection:
   - Dijkstra's algorithm: Efficient for non-negative weights, O(E log V) time complexity
   - Bellman-Ford algorithm: Handles negative weights, O(VE) time complexity
   - BFS: Optimal for unweighted graphs or graphs with equal weights, O(V + E) time complexity

2. Problem Interpretation:
   - Understanding that the minimum time is the maximum distance from the source to any node
   - Recognizing that if any node is unreachable, the signal can't reach all nodes

3. Edge Cases:
   - Single node graph
   - Disconnected components
   - Source node with no outgoing edges
   - Cycles in the graph

4. Optimizations:
   - Early termination if only interested in a specific target node
   - Using set instead of priority queue for better performance in some cases
   - Handling special cases (e.g., all weights are equal) with more efficient algorithms

5. Real-world Applications:
   - Network routing protocols
   - Signal propagation in communication networks
   - Traffic flow analysis
   - Distribution systems (water, electricity, etc.)

COMMON MISTAKES TO AVOID:
1. Returning the sum of distances instead of the maximum distance
2. Not handling unreachable nodes correctly
3. Confusing 0-indexed and 1-indexed nodes
4. Incorrect implementation of Dijkstra's algorithm or priority queue
5. Not checking for disconnected components

RELATED PROBLEMS:
1. Cheapest Flights Within K Stops
2. Path With Minimum Effort
3. Number of Ways to Arrive at Destination
4. Swim in Rising Water
5. Path With Maximum Probability
*/
