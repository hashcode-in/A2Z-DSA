/*
PROBLEM: Find the City With the Smallest Number of Neighbors at a Threshold Distance
DIFFICULTY: Medium
COMPANIES: Amazon, Microsoft, Google
LEETCODE: https://leetcode.com/problems/find-the-city-with-the-smallest-number-of-neighbors-at-a-threshold-distance/

PROBLEM STATEMENT:
There are n cities numbered from 0 to n-1. Given the array edges where edges[i] = [from_i, to_i, weight_i] represents a bidirectional edge between cities from_i and to_i with weight_i, and a distanceThreshold.

Return the city with the smallest number of cities that are reachable through some path and whose distance is at most distanceThreshold. If there are multiple such cities, return the city with the greatest number.

Example:
Input: n = 4, edges = [[0,1,3],[1,2,1],[1,3,4],[2,3,1]], distanceThreshold = 4
Output: 3
Explanation: The neighbor cities of city 0 are [0,1], for city 1 they are [0,1,2,3], for city 2 they are [1,2,3], and for city 3 they are [1,2,3].
City 3 has the smallest number of reachable cities at distance <= 4 (only 3 cities), and if there are multiple cities with the same number, we choose the one with the largest index (city 3).

APPROACH & INTUITION:
This problem requires finding the number of cities reachable from each city within a given distance threshold. We can use any of the shortest path algorithms:

1. Floyd-Warshall Algorithm: Compute all-pairs shortest paths and then count the number of reachable cities for each city.
2. Dijkstra's Algorithm: Run it from each city to find all shortest paths.
3. Bellman-Ford Algorithm: Another option for single-source shortest paths.

The Floyd-Warshall algorithm is the most straightforward choice for this problem since we need all-pairs shortest paths:

1. Compute the shortest path distances between all pairs of cities using Floyd-Warshall.
2. For each city, count how many other cities are reachable within the distance threshold.
3. Return the city with the minimum count (and highest index if there are ties).

TIME COMPLEXITY: O(n³) due to the Floyd-Warshall algorithm
SPACE COMPLEXITY: O(n²) for the distance matrix

SDE II INTERVIEW FOCUS:
- Understanding when to use which shortest path algorithm
- Implementing Floyd-Warshall efficiently
- Handling edge cases (disconnected cities, ties in the result)
- Analyzing the time and space complexity correctly

VARIATIONS:
1. Find all cities that can reach at most k other cities within threshold distance
2. Find the city that can reach the maximum number of other cities within threshold distance
3. Find the minimum threshold distance such that a specific city can reach all other cities
*/

#include <bits/stdc++.h>
using namespace std;

class CityWithSmallestNeighbors {
public:
    // APPROACH 1: Using Floyd-Warshall Algorithm
    static int findCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        // Initialize the distance matrix with infinity
        vector<vector<int>> dist(n, vector<int>(n, INT_MAX));
        
        // Set distance from a city to itself as 0
        for (int i = 0; i < n; i++) {
            dist[i][i] = 0;
        }
        
        // Fill the distance matrix with the given edges
        for (const auto& edge : edges) {
            int from = edge[0];
            int to = edge[1];
            int weight = edge[2];
            
            // Since it's a bidirectional graph, update both directions
            dist[from][to] = weight;
            dist[to][from] = weight;
        }
        
        // Floyd-Warshall algorithm to find shortest paths between all pairs of cities
        for (int k = 0; k < n; k++) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    // If the path from i to j through k exists and is shorter
                    if (dist[i][k] != INT_MAX && dist[k][j] != INT_MAX && 
                        dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                    }
                }
            }
        }
        
        // For each city, count how many cities are reachable within the threshold
        int minReachable = n;
        int resultCity = -1;
        
        for (int i = 0; i < n; i++) {
            int reachable = 0;
            
            for (int j = 0; j < n; j++) {
                if (i != j && dist[i][j] <= distanceThreshold) {
                    reachable++;
                }
            }
            
            // Update result if this city has fewer reachable cities
            // or the same number but a higher index
            if (reachable <= minReachable) {
                minReachable = reachable;
                resultCity = i;
            }
        }
        
        return resultCity;
    }
    
    // APPROACH 2: Using Dijkstra's Algorithm for each city
    static int findCityDijkstra(int n, vector<vector<int>>& edges, int distanceThreshold) {
        // Create adjacency list
        vector<vector<pair<int, int>>> adj(n);
        for (const auto& edge : edges) {
            int from = edge[0];
            int to = edge[1];
            int weight = edge[2];
            
            // Since it's a bidirectional graph, add edges in both directions
            adj[from].push_back({to, weight});
            adj[to].push_back({from, weight});
        }
        
        int minReachable = n;
        int resultCity = -1;
        
        // Run Dijkstra's from each city
        for (int city = 0; city < n; city++) {
            // Run Dijkstra's algorithm from this city
            vector<int> distances = dijkstra(n, adj, city);
            
            // Count reachable cities within threshold
            int reachable = 0;
            for (int j = 0; j < n; j++) {
                if (city != j && distances[j] <= distanceThreshold) {
                    reachable++;
                }
            }
            
            // Update result if this city has fewer reachable cities
            // or the same number but a higher index
            if (reachable <= minReachable) {
                minReachable = reachable;
                resultCity = city;
            }
        }
        
        return resultCity;
    }
    
    // Helper function: Dijkstra's algorithm for single source shortest paths
    static vector<int> dijkstra(int n, vector<vector<pair<int, int>>>& adj, int src) {
        // Initialize distances to all nodes as infinity
        vector<int> dist(n, INT_MAX);
        dist[src] = 0;
        
        // Priority queue for Dijkstra's: (distance, node)
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
        pq.push({0, src});
        
        // Dijkstra's algorithm
        while (!pq.empty()) {
            auto [distance, node] = pq.top();
            pq.pop();
            
            // Skip if this is an outdated entry
            if (distance > dist[node]) {
                continue;
            }
            
            // Process all neighbors
            for (const auto& [neighbor, weight] : adj[node]) {
                // If we found a shorter path to neighbor
                if (dist[node] + weight < dist[neighbor]) {
                    dist[neighbor] = dist[node] + weight;
                    pq.push({dist[neighbor], neighbor});
                }
            }
        }
        
        return dist;
    }
    
    // VARIATION 1: Find all cities that can reach at most K other cities within threshold distance
    static vector<int> findCitiesWithAtMostKNeighbors(int n, vector<vector<int>>& edges, int distanceThreshold, int k) {
        // Initialize the distance matrix with infinity
        vector<vector<int>> dist(n, vector<int>(n, INT_MAX));
        
        // Set distance from a city to itself as 0
        for (int i = 0; i < n; i++) {
            dist[i][i] = 0;
        }
        
        // Fill the distance matrix with the given edges
        for (const auto& edge : edges) {
            int from = edge[0];
            int to = edge[1];
            int weight = edge[2];
            
            // Since it's a bidirectional graph, update both directions
            dist[from][to] = weight;
            dist[to][from] = weight;
        }
        
        // Floyd-Warshall algorithm to find shortest paths between all pairs of cities
        for (int k = 0; k < n; k++) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    // If the path from i to j through k exists and is shorter
                    if (dist[i][k] != INT_MAX && dist[k][j] != INT_MAX && 
                        dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                    }
                }
            }
        }
        
        // For each city, count how many cities are reachable within the threshold
        vector<int> result;
        
        for (int i = 0; i < n; i++) {
            int reachable = 0;
            
            for (int j = 0; j < n; j++) {
                if (i != j && dist[i][j] <= distanceThreshold) {
                    reachable++;
                }
            }
            
            // Add to result if this city reaches at most k other cities
            if (reachable <= k) {
                result.push_back(i);
            }
        }
        
        return result;
    }
    
    // VARIATION 2: Find the city that can reach the maximum number of other cities within threshold distance
    static int findCityWithMaxNeighbors(int n, vector<vector<int>>& edges, int distanceThreshold) {
        // Initialize the distance matrix with infinity
        vector<vector<int>> dist(n, vector<int>(n, INT_MAX));
        
        // Set distance from a city to itself as 0
        for (int i = 0; i < n; i++) {
            dist[i][i] = 0;
        }
        
        // Fill the distance matrix with the given edges
        for (const auto& edge : edges) {
            int from = edge[0];
            int to = edge[1];
            int weight = edge[2];
            
            // Since it's a bidirectional graph, update both directions
            dist[from][to] = weight;
            dist[to][from] = weight;
        }
        
        // Floyd-Warshall algorithm to find shortest paths between all pairs of cities
        for (int k = 0; k < n; k++) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    // If the path from i to j through k exists and is shorter
                    if (dist[i][k] != INT_MAX && dist[k][j] != INT_MAX && 
                        dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                    }
                }
            }
        }
        
        // For each city, count how many cities are reachable within the threshold
        int maxReachable = -1;
        int resultCity = -1;
        
        for (int i = 0; i < n; i++) {
            int reachable = 0;
            
            for (int j = 0; j < n; j++) {
                if (i != j && dist[i][j] <= distanceThreshold) {
                    reachable++;
                }
            }
            
            // Update result if this city has more reachable cities
            // or the same number but a higher index
            if (reachable > maxReachable || (reachable == maxReachable && i > resultCity)) {
                maxReachable = reachable;
                resultCity = i;
            }
        }
        
        return resultCity;
    }
    
    // VARIATION 3: Find the minimum threshold distance such that a specific city can reach all other cities
    static int findMinThreshold(int n, vector<vector<int>>& edges, int city) {
        // Create adjacency list
        vector<vector<pair<int, int>>> adj(n);
        for (const auto& edge : edges) {
            int from = edge[0];
            int to = edge[1];
            int weight = edge[2];
            
            // Since it's a bidirectional graph, add edges in both directions
            adj[from].push_back({to, weight});
            adj[to].push_back({from, weight});
        }
        
        // Run Dijkstra's algorithm from the specified city
        vector<int> distances = dijkstra(n, adj, city);
        
        // Find the maximum distance to any reachable city
        int maxDistance = 0;
        for (int i = 0; i < n; i++) {
            if (i != city) {
                if (distances[i] == INT_MAX) {
                    // If a city is unreachable, there's no threshold that works
                    return -1;
                }
                maxDistance = max(maxDistance, distances[i]);
            }
        }
        
        return maxDistance;
    }
};

// Test cases
int main() {
    cout << "=== CITY WITH SMALLEST NUMBER OF NEIGHBORS ===\n\n";
    
    // Test Case 1: Basic example
    cout << "Test Case 1: Basic example\n";
    vector<vector<int>> edges1 = {
        {0, 1, 3}, {1, 2, 1}, {1, 3, 4}, {2, 3, 1}
    };
    int n1 = 4, distanceThreshold1 = 4;
    
    cout << "Graph with " << n1 << " cities and the following edges:\n";
    for (const auto& edge : edges1) {
        cout << edge[0] << " <-> " << edge[1] << " (distance: " << edge[2] << ")\n";
    }
    cout << "Distance threshold: " << distanceThreshold1 << endl;
    
    int result1_floyd = CityWithSmallestNeighbors::findCity(n1, edges1, distanceThreshold1);
    int result1_dijkstra = CityWithSmallestNeighbors::findCityDijkstra(n1, edges1, distanceThreshold1);
    
    cout << "City with smallest number of neighbors (Floyd-Warshall): " << result1_floyd << endl;
    cout << "City with smallest number of neighbors (Dijkstra): " << result1_dijkstra << endl;
    
    // Test Case 2: Larger example
    cout << "\nTest Case 2: Larger example\n";
    vector<vector<int>> edges2 = {
        {0, 1, 2}, {0, 4, 8}, {1, 2, 3}, {1, 4, 2}, 
        {2, 3, 1}, {3, 4, 1}
    };
    int n2 = 5, distanceThreshold2 = 2;
    
    cout << "Graph with " << n2 << " cities and the following edges:\n";
    for (const auto& edge : edges2) {
        cout << edge[0] << " <-> " << edge[1] << " (distance: " << edge[2] << ")\n";
    }
    cout << "Distance threshold: " << distanceThreshold2 << endl;
    
    int result2 = CityWithSmallestNeighbors::findCity(n2, edges2, distanceThreshold2);
    cout << "City with smallest number of neighbors: " << result2 << endl;
    
    // Test Case 3: Cities with at most K neighbors
    cout << "\nTest Case 3: Cities with at most K neighbors\n";
    vector<vector<int>> edges3 = {
        {0, 1, 3}, {1, 2, 1}, {1, 3, 4}, {2, 3, 1}
    };
    int n3 = 4, distanceThreshold3 = 4, k3 = 3;
    
    cout << "Graph with " << n3 << " cities and the following edges:\n";
    for (const auto& edge : edges3) {
        cout << edge[0] << " <-> " << edge[1] << " (distance: " << edge[2] << ")\n";
    }
    cout << "Distance threshold: " << distanceThreshold3 << ", K: " << k3 << endl;
    
    vector<int> cities3 = CityWithSmallestNeighbors::findCitiesWithAtMostKNeighbors(n3, edges3, distanceThreshold3, k3);
    cout << "Cities with at most " << k3 << " neighbors: ";
    for (int city : cities3) {
        cout << city << " ";
    }
    cout << endl;
    
    // Test Case 4: City with maximum neighbors
    cout << "\nTest Case 4: City with maximum neighbors\n";
    vector<vector<int>> edges4 = {
        {0, 1, 3}, {1, 2, 1}, {1, 3, 4}, {2, 3, 1}
    };
    int n4 = 4, distanceThreshold4 = 4;
    
    cout << "Graph with " << n4 << " cities and the following edges:\n";
    for (const auto& edge : edges4) {
        cout << edge[0] << " <-> " << edge[1] << " (distance: " << edge[2] << ")\n";
    }
    cout << "Distance threshold: " << distanceThreshold4 << endl;
    
    int result4 = CityWithSmallestNeighbors::findCityWithMaxNeighbors(n4, edges4, distanceThreshold4);
    cout << "City with maximum number of neighbors: " << result4 << endl;
    
    // Test Case 5: Minimum threshold to reach all cities
    cout << "\nTest Case 5: Minimum threshold to reach all cities\n";
    vector<vector<int>> edges5 = {
        {0, 1, 3}, {1, 2, 1}, {1, 3, 4}, {2, 3, 1}
    };
    int n5 = 4, city5 = 1;
    
    cout << "Graph with " << n5 << " cities and the following edges:\n";
    for (const auto& edge : edges5) {
        cout << edge[0] << " <-> " << edge[1] << " (distance: " << edge[2] << ")\n";
    }
    cout << "Source city: " << city5 << endl;
    
    int minThreshold5 = CityWithSmallestNeighbors::findMinThreshold(n5, edges5, city5);
    cout << "Minimum threshold for city " << city5 << " to reach all other cities: " 
         << (minThreshold5 == -1 ? "Not possible" : to_string(minThreshold5)) << endl;
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Algorithm Selection:
   - Floyd-Warshall is often the simplest choice for all-pairs shortest paths
   - Dijkstra's is more efficient for sparse graphs but needs to be run from each source
   - Time complexity trade-offs: Floyd-Warshall O(V³) vs Dijkstra's O(V * E log V)

2. Problem Interpretation:
   - Understanding that we need to count cities within the threshold, not the sum of distances
   - Correctly handling ties by choosing the city with the highest index
   - Recognizing that a city is always reachable from itself but shouldn't be counted

3. Edge Cases:
   - Disconnected components in the graph
   - Nodes with the same number of reachable cities
   - No edges from a particular city
   - All cities can reach the same number of other cities

4. Optimizations:
   - Using an adjacency matrix for dense graphs
   - Early termination if we know a city can't be the answer
   - Checking connectivity before running the algorithm

5. Real-world Applications:
   - Network planning and optimization
   - Facility location problems
   - Evacuation planning
   - Service area analysis

COMMON MISTAKES TO AVOID:
1. Not initializing the distance matrix correctly (self-distance should be 0)
2. Forgetting to handle bidirectional edges
3. Incorrectly updating the minimum reachable count (should be <=, not <)
4. Counting a city as reachable from itself
5. Not handling INT_MAX correctly in relaxation step

RELATED PROBLEMS:
1. Minimum Height Trees
2. All Paths from Source to Target
3. Network Delay Time
4. Cheapest Flights Within K Stops
5. Path with Maximum Minimum Value
*/
