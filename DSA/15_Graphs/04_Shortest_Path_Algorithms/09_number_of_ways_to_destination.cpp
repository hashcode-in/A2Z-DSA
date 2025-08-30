/*
PROBLEM: Number of Ways to Arrive at Destination
DIFFICULTY: Medium
COMPANIES: Google, Amazon, Facebook, Microsoft
LEETCODE: https://leetcode.com/problems/number-of-ways-to-arrive-at-destination/

PROBLEM STATEMENT:
You are in a city with n intersections numbered from 0 to n-1 with bi-directional roads between some intersections. The inputs are generated such that you can reach any intersection from any other intersection and that there is at most one road between any two intersections.

You are given an integer n and a 2D integer array roads where roads[i] = [u_i, v_i, time_i] means that there is a road between intersections u_i and v_i that takes time_i minutes to travel.

Return the number of ways you can go from intersection 0 to intersection n-1 in the shortest amount of time. Since the answer may be large, return it modulo 10^9 + 7.

Example:
Input: n = 7, roads = [[0,6,7],[0,1,2],[1,2,3],[1,3,3],[6,3,3],[3,5,1],[6,5,1],[2,5,1],[0,4,5],[4,6,2]]
Output: 4
Explanation: The shortest amount of time it takes to go from intersection 0 to intersection 6 is 7 minutes.
The four ways to get there in 7 minutes are:
- 0 → 6
- 0 → 4 → 6
- 0 → 1 → 2 → 5 → 6
- 0 → 1 → 3 → 5 → 6

APPROACH & INTUITION:
This problem combines Dijkstra's algorithm with counting the number of shortest paths.

1. We first need to find the shortest time to reach the destination using Dijkstra's algorithm.
2. As we run Dijkstra's, we also need to keep track of the number of ways to reach each node with the current shortest time.
3. If we find a new shorter path to a node, we update the count to the count of the previous node.
4. If we find a path with the same length as the current shortest path, we add to the count.

The key insight is that we need to modify the standard Dijkstra's algorithm to not only find the shortest paths but also count how many such paths exist.

TIME COMPLEXITY: O(E log V) for Dijkstra's algorithm, where E is the number of edges and V is the number of vertices
SPACE COMPLEXITY: O(V + E) for the priority queue and adjacency list

SDE II INTERVIEW FOCUS:
- Understanding how to modify standard algorithms for specific requirements
- Handling modular arithmetic correctly
- Managing edge cases (duplicate paths, multiple shortest paths)
- Time and space complexity analysis

VARIATIONS:
1. Find all shortest paths (not just count them)
2. Find the number of paths within a certain percentage of the shortest time
3. Count paths with exactly k edges
*/

#include <bits/stdc++.h>
using namespace std;

class NumberOfWaysToDestination {
public:
    // APPROACH: Modified Dijkstra's Algorithm with path counting
    static int countPaths(int n, vector<vector<int>>& roads) {
        const int MOD = 1e9 + 7;
        
        // Create adjacency list: [to, time]
        vector<vector<pair<int, int>>> adj(n);
        for (const auto& road : roads) {
            int from = road[0];
            int to = road[1];
            int time = road[2];
            adj[from].push_back({to, time});
            adj[to].push_back({from, time}); // Bi-directional roads
        }
        
        // Initialize distances to all nodes as infinity and ways as 0
        vector<long long> dist(n, LLONG_MAX);
        vector<int> ways(n, 0);
        
        // Source node: distance = 0, ways = 1
        dist[0] = 0;
        ways[0] = 1;
        
        // Priority queue for Dijkstra's: (distance, node)
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
        pq.push({0, 0});
        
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
                // If this is a shorter path to neighbor
                if (dist[node] + weight < dist[neighbor]) {
                    dist[neighbor] = dist[node] + weight;
                    ways[neighbor] = ways[node];
                    pq.push({dist[neighbor], neighbor});
                }
                // If this is another path with the same length
                else if (dist[node] + weight == dist[neighbor]) {
                    ways[neighbor] = (ways[neighbor] + ways[node]) % MOD;
                }
            }
        }
        
        // Return the number of ways to reach the destination
        return ways[n - 1];
    }
    
    // VARIATION 1: Find all shortest paths
    static vector<vector<int>> findAllShortestPaths(int n, vector<vector<int>>& roads) {
        // Create adjacency list: [to, time]
        vector<vector<pair<int, int>>> adj(n);
        for (const auto& road : roads) {
            int from = road[0];
            int to = road[1];
            int time = road[2];
            adj[from].push_back({to, time});
            adj[to].push_back({from, time}); // Bi-directional roads
        }
        
        // Initialize distances to all nodes as infinity
        vector<long long> dist(n, LLONG_MAX);
        dist[0] = 0;
        
        // Run Dijkstra's to find shortest distances
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
        pq.push({0, 0});
        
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
        
        // Find all paths with BFS
        vector<vector<int>> result;
        queue<vector<int>> q;
        q.push({0}); // Start with path containing just the source
        
        while (!q.empty()) {
            vector<int> path = q.front();
            q.pop();
            
            int node = path.back();
            
            // If we reached the destination
            if (node == n - 1) {
                result.push_back(path);
                continue;
            }
            
            // Try all neighbors
            for (const auto& [neighbor, weight] : adj[node]) {
                // Only consider neighbors on shortest paths
                if (dist[node] + weight == dist[neighbor]) {
                    path.push_back(neighbor);
                    q.push(path);
                    path.pop_back(); // Backtrack
                }
            }
        }
        
        return result;
    }
    
    // VARIATION 2: Find the number of paths within a certain percentage of the shortest time
    static int countPathsWithinPercentage(int n, vector<vector<int>>& roads, double percentage) {
        // Create adjacency list: [to, time]
        vector<vector<pair<int, int>>> adj(n);
        for (const auto& road : roads) {
            int from = road[0];
            int to = road[1];
            int time = road[2];
            adj[from].push_back({to, time});
            adj[to].push_back({from, time}); // Bi-directional roads
        }
        
        // Find the shortest distance to destination
        vector<long long> dist(n, LLONG_MAX);
        dist[0] = 0;
        
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
        pq.push({0, 0});
        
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
        
        long long shortestTime = dist[n - 1];
        long long maxAllowedTime = shortestTime * (1 + percentage / 100.0);
        
        // Count paths within the allowed time using BFS
        int count = 0;
        queue<pair<int, long long>> q; // (node, time so far)
        q.push({0, 0});
        
        while (!q.empty()) {
            auto [node, time] = q.front();
            q.pop();
            
            // If we reached the destination within the allowed time
            if (node == n - 1 && time <= maxAllowedTime) {
                count++;
                continue;
            }
            
            // Try all neighbors
            for (const auto& [neighbor, weight] : adj[node]) {
                long long newTime = time + weight;
                // Only consider paths that don't exceed the maximum allowed time
                if (newTime <= maxAllowedTime) {
                    q.push({neighbor, newTime});
                }
            }
        }
        
        return count;
    }
    
    // VARIATION 3: Count paths with exactly k edges
    static int countPathsWithKEdges(int n, vector<vector<int>>& roads, int k) {
        // Create adjacency list
        vector<vector<int>> adj(n);
        for (const auto& road : roads) {
            int from = road[0];
            int to = road[1];
            adj[from].push_back(to);
            adj[to].push_back(from); // Bi-directional roads
        }
        
        // BFS to count paths with exactly k edges
        int count = 0;
        queue<pair<int, int>> q; // (node, edges so far)
        q.push({0, 0});
        
        while (!q.empty()) {
            auto [node, edges] = q.front();
            q.pop();
            
            // If we've used exactly k edges and reached the destination
            if (edges == k && node == n - 1) {
                count++;
                continue;
            }
            
            // If we've used more than k edges, don't explore further
            if (edges >= k) {
                continue;
            }
            
            // Try all neighbors
            for (int neighbor : adj[node]) {
                q.push({neighbor, edges + 1});
            }
        }
        
        return count;
    }
};

// Test cases
int main() {
    cout << "=== NUMBER OF WAYS TO ARRIVE AT DESTINATION ===\n\n";
    
    // Test Case 1: Basic example
    cout << "Test Case 1: Basic example\n";
    vector<vector<int>> roads1 = {
        {0, 6, 7}, {0, 1, 2}, {1, 2, 3}, {1, 3, 3}, {6, 3, 3},
        {3, 5, 1}, {6, 5, 1}, {2, 5, 1}, {0, 4, 5}, {4, 6, 2}
    };
    int n1 = 7;
    
    cout << "City with " << n1 << " intersections and the following roads:\n";
    for (const auto& road : roads1) {
        cout << road[0] << " <-> " << road[1] << " (time: " << road[2] << ")\n";
    }
    
    int ways1 = NumberOfWaysToDestination::countPaths(n1, roads1);
    cout << "Number of ways to reach destination in shortest time: " << ways1 << endl;
    
    // Test Case 2: Only one path
    cout << "\nTest Case 2: Only one path\n";
    vector<vector<int>> roads2 = {
        {0, 1, 1}, {1, 2, 1}, {2, 3, 1}
    };
    int n2 = 4;
    
    cout << "City with " << n2 << " intersections and the following roads:\n";
    for (const auto& road : roads2) {
        cout << road[0] << " <-> " << road[1] << " (time: " << road[2] << ")\n";
    }
    
    int ways2 = NumberOfWaysToDestination::countPaths(n2, roads2);
    cout << "Number of ways to reach destination in shortest time: " << ways2 << endl;
    
    // Test Case 3: Multiple paths with same length
    cout << "\nTest Case 3: Multiple paths with same length\n";
    vector<vector<int>> roads3 = {
        {0, 1, 1}, {0, 2, 1}, {1, 3, 1}, {2, 3, 1}
    };
    int n3 = 4;
    
    cout << "City with " << n3 << " intersections and the following roads:\n";
    for (const auto& road : roads3) {
        cout << road[0] << " <-> " << road[1] << " (time: " << road[2] << ")\n";
    }
    
    int ways3 = NumberOfWaysToDestination::countPaths(n3, roads3);
    cout << "Number of ways to reach destination in shortest time: " << ways3 << endl;
    
    // Test Case 4: Find all shortest paths
    cout << "\nTest Case 4: Find all shortest paths\n";
    vector<vector<int>> roads4 = {
        {0, 1, 1}, {0, 2, 1}, {1, 3, 1}, {2, 3, 1}
    };
    int n4 = 4;
    
    cout << "City with " << n4 << " intersections and the following roads:\n";
    for (const auto& road : roads4) {
        cout << road[0] << " <-> " << road[1] << " (time: " << road[2] << ")\n";
    }
    
    vector<vector<int>> paths4 = NumberOfWaysToDestination::findAllShortestPaths(n4, roads4);
    cout << "All shortest paths to destination (" << paths4.size() << " paths):\n";
    for (const auto& path : paths4) {
        for (size_t i = 0; i < path.size(); i++) {
            cout << path[i];
            if (i < path.size() - 1) cout << " -> ";
        }
        cout << endl;
    }
    
    // Test Case 5: Paths within percentage of shortest time
    cout << "\nTest Case 5: Paths within percentage of shortest time\n";
    vector<vector<int>> roads5 = {
        {0, 1, 10}, {0, 2, 10}, {1, 3, 10}, {2, 3, 10}, {0, 3, 25}
    };
    int n5 = 4;
    double percentage5 = 20.0; // 20% more than the shortest time
    
    cout << "City with " << n5 << " intersections and the following roads:\n";
    for (const auto& road : roads5) {
        cout << road[0] << " <-> " << road[1] << " (time: " << road[2] << ")\n";
    }
    cout << "Looking for paths within " << percentage5 << "% of the shortest time\n";
    
    int withinPercentage5 = NumberOfWaysToDestination::countPathsWithinPercentage(n5, roads5, percentage5);
    cout << "Number of paths within percentage: " << withinPercentage5 << endl;
    
    // Test Case 6: Paths with exactly k edges
    cout << "\nTest Case 6: Paths with exactly k edges\n";
    vector<vector<int>> roads6 = {
        {0, 1, 1}, {0, 2, 1}, {1, 3, 1}, {2, 3, 1}, {1, 2, 1}
    };
    int n6 = 4;
    int k6 = 2; // Exactly 2 edges
    
    cout << "City with " << n6 << " intersections and the following roads:\n";
    for (const auto& road : roads6) {
        cout << road[0] << " <-> " << road[1] << " (time: " << road[2] << ")\n";
    }
    cout << "Looking for paths with exactly " << k6 << " edges\n";
    
    int withKEdges6 = NumberOfWaysToDestination::countPathsWithKEdges(n6, roads6, k6);
    cout << "Number of paths with exactly " << k6 << " edges: " << withKEdges6 << endl;
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Algorithm Design:
   - How to modify Dijkstra's algorithm to count paths
   - When to update the count (only when finding a shorter path or equal path)
   - How to handle modular arithmetic to prevent overflow

2. Edge Cases:
   - No path to destination
   - Exactly one path to destination
   - Multiple paths with the same length
   - Cycles in the graph

3. Time and Space Complexity:
   - O(E log V) time complexity for Dijkstra's algorithm
   - O(V + E) space complexity for the adjacency list and priority queue
   - The impact of path counting on the overall complexity

4. Optimization Techniques:
   - Using a priority queue for efficient selection of next node
   - Early termination when the destination is reached (though not applicable for this problem)
   - Pruning paths that are guaranteed to be longer than the shortest path

5. Real-world Applications:
   - Traffic routing systems
   - Network packet routing
   - GPS navigation with alternative routes
   - City planning and transportation optimization

COMMON MISTAKES TO AVOID:
1. Not handling modular arithmetic correctly
2. Forgetting to count paths when finding equal-length alternatives
3. Counting the same path multiple times (avoid by using a visited set)
4. Incorrectly initializing the number of ways for the source node
5. Overflow issues when dealing with large graphs and distances

RELATED PROBLEMS:
1. All Paths from Source to Target
2. Cheapest Flights Within K Stops
3. Path with Maximum Probability
4. Path with Minimum Effort
5. Network Delay Time
*/
