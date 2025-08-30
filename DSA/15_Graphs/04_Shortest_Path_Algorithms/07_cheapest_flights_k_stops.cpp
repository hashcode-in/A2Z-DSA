/*
PROBLEM: Cheapest Flights Within K Stops
DIFFICULTY: Medium
COMPANIES: Amazon, Google, Microsoft, Facebook, Uber
LEETCODE: https://leetcode.com/problems/cheapest-flights-within-k-stops/

PROBLEM STATEMENT:
There are n cities connected by some number of flights. Each flight starts from city u, ends at city v, and has a price w.
You are given an array flights where flights[i] = [from_i, to_i, price_i] indicating that there is a flight from city from_i to city to_i with cost price_i.
You are also given three integers src, dst, and k. Return the cheapest price from src to dst with at most k stops. If there is no such route, return -1.

Note: A stop is defined as an intermediate city, not including the starting or ending city. For example, a flight from city A to city C with a stop at city B counts as 1 stop.

Example:
Input: n = 4, flights = [[0,1,100],[1,2,100],[2,3,100],[0,3,500]], src = 0, dst = 3, k = 1
Output: 500
Explanation: The cheapest route from 0 to 3 is [0,3] with a cost of 500. The route [0,1,2,3] has a cost of 300 but has 2 stops, which exceeds the limit of 1.

APPROACH & INTUITION:
This is a variation of the shortest path problem with an additional constraint on the number of stops.

We can use several approaches:
1. Modified BFS: Use BFS to explore all paths with at most k+1 edges (or k stops)
2. Modified Dijkstra's: Standard Dijkstra's algorithm but keep track of the number of stops
3. Dynamic Programming: Use DP to build solutions bottom-up, considering the number of stops

The BFS approach is often simpler to implement for this problem:
- Use a queue to keep track of (node, cost, stops) triples
- Process nodes in order of increasing stops (not necessarily increasing cost)
- Keep track of the minimum cost to reach each node with at most k stops
- If we find a path to the destination with fewer than k stops, update the answer

TIME COMPLEXITY: O(E * K) where E is the number of flights and K is the maximum number of stops
SPACE COMPLEXITY: O(V) for the queue and distance array

SDE II INTERVIEW FOCUS:
- Understanding how to modify standard graph algorithms for specific constraints
- Handling edge cases (no path exists, negative weights, cycles)
- Comparing different approaches (BFS vs Dijkstra vs DP) and their trade-offs
- Time and space complexity analysis

VARIATIONS:
1. Find all routes within budget and stop constraints
2. Find the route with minimum stops within a budget
3. Find the cheapest route with exactly k stops
*/

#include <bits/stdc++.h>
using namespace std;

class CheapestFlightsKStops {
public:
    // APPROACH 1: BFS to find cheapest flight with at most k stops
    static int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        // Create adjacency list: [to, price]
        vector<vector<pair<int, int>>> adj(n);
        for (const auto& flight : flights) {
            int from = flight[0];
            int to = flight[1];
            int price = flight[2];
            adj[from].push_back({to, price});
        }
        
        // Initialize distances to all nodes as infinity
        vector<int> dist(n, INT_MAX);
        dist[src] = 0;
        
        // Queue for BFS: (node, cost, stops)
        queue<tuple<int, int, int>> q;
        q.push({src, 0, 0}); // Start with source, cost 0, and 0 stops
        
        // BFS
        int minCost = INT_MAX;
        
        while (!q.empty()) {
            auto [node, cost, stops] = q.front();
            q.pop();
            
            // If we reached the destination, update the minimum cost
            if (node == dst) {
                minCost = min(minCost, cost);
                continue;
            }
            
            // If we've used up all stops, don't explore further
            if (stops > k) {
                continue;
            }
            
            // Explore all neighbors
            for (const auto& [neighbor, price] : adj[node]) {
                // Only consider this path if it's potentially better
                // We use `cost + price` to compare against `dist[neighbor]` as a pruning strategy
                if (cost + price < dist[neighbor]) {
                    dist[neighbor] = cost + price;
                    q.push({neighbor, cost + price, stops + 1});
                }
            }
        }
        
        return minCost == INT_MAX ? -1 : minCost;
    }
    
    // APPROACH 2: Modified Dijkstra's algorithm
    static int findCheapestPriceDijkstra(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        // Create adjacency list: [to, price]
        vector<vector<pair<int, int>>> adj(n);
        for (const auto& flight : flights) {
            int from = flight[0];
            int to = flight[1];
            int price = flight[2];
            adj[from].push_back({to, price});
        }
        
        // Priority queue for Dijkstra's: (cost, node, stops)
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> pq;
        pq.push({0, src, 0}); // Start with source, cost 0, and 0 stops
        
        // Keep track of minimum stops to reach each node
        // We don't use a distance array because a cheaper path might use more stops
        vector<vector<int>> visited(n, vector<int>(k + 2, INT_MAX));
        visited[src][0] = 0;
        
        // Dijkstra's algorithm
        while (!pq.empty()) {
            auto [cost, node, stops] = pq.top();
            pq.pop();
            
            // If we reached the destination
            if (node == dst) {
                return cost;
            }
            
            // If we've used up all stops, don't explore further
            if (stops > k) {
                continue;
            }
            
            // Explore all neighbors
            for (const auto& [neighbor, price] : adj[node]) {
                // Only consider this path if it's better than what we've seen so far
                if (cost + price < visited[neighbor][stops + 1]) {
                    visited[neighbor][stops + 1] = cost + price;
                    pq.push({cost + price, neighbor, stops + 1});
                }
            }
        }
        
        return -1; // No path found
    }
    
    // APPROACH 3: Dynamic Programming
    static int findCheapestPriceDP(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        // Create a 2D DP table: dp[stops][node] = min cost to reach node with at most 'stops' stops
        vector<vector<int>> dp(k + 2, vector<int>(n, INT_MAX));
        
        // Base case: Cost to reach src with 0 stops is 0
        dp[0][src] = 0;
        
        // Fill the DP table
        for (int stops = 1; stops <= k + 1; stops++) {
            dp[stops][src] = 0; // It costs 0 to stay at the source
            
            for (const auto& flight : flights) {
                int from = flight[0];
                int to = flight[1];
                int price = flight[2];
                
                // If we can reach 'from' with (stops-1) stops
                if (dp[stops - 1][from] != INT_MAX) {
                    // Try to update the cost to reach 'to' with 'stops' stops
                    dp[stops][to] = min(dp[stops][to], dp[stops - 1][from] + price);
                }
            }
        }
        
        // Return the minimum cost to reach dst with at most k+1 edges (k stops)
        return dp[k + 1][dst] == INT_MAX ? -1 : dp[k + 1][dst];
    }
    
    // VARIATION 1: Find all routes within budget and stop constraints
    static vector<vector<int>> findAllRoutes(int n, vector<vector<int>>& flights, int src, int dst, int k, int budget) {
        // Create adjacency list: [to, price]
        vector<vector<pair<int, int>>> adj(n);
        for (const auto& flight : flights) {
            int from = flight[0];
            int to = flight[1];
            int price = flight[2];
            adj[from].push_back({to, price});
        }
        
        // Vector to store all valid routes
        vector<vector<int>> result;
        
        // Current route being explored
        vector<int> route = {src};
        
        // DFS to find all routes
        dfsRoutes(adj, src, dst, k, budget, 0, 0, route, result);
        
        return result;
    }
    
    static void dfsRoutes(vector<vector<pair<int, int>>>& adj, int node, int dst, int k, int budget, 
                          int stops, int cost, vector<int>& route, vector<vector<int>>& result) {
        // If we reached the destination
        if (node == dst) {
            // Check if route is within budget
            if (cost <= budget) {
                result.push_back(route);
            }
            return;
        }
        
        // If we've used up all stops or exceeded budget, don't explore further
        if (stops > k || cost > budget) {
            return;
        }
        
        // Explore all neighbors
        for (const auto& [neighbor, price] : adj[node]) {
            // Check if adding this flight keeps us within budget
            if (cost + price <= budget) {
                route.push_back(neighbor);
                dfsRoutes(adj, neighbor, dst, k, budget, stops + 1, cost + price, route, result);
                route.pop_back(); // Backtrack
            }
        }
    }
    
    // VARIATION 2: Find the route with minimum stops within a budget
    static pair<int, vector<int>> findMinStopsRoute(int n, vector<vector<int>>& flights, int src, int dst, int budget) {
        // Create adjacency list: [to, price]
        vector<vector<pair<int, int>>> adj(n);
        for (const auto& flight : flights) {
            int from = flight[0];
            int to = flight[1];
            int price = flight[2];
            adj[from].push_back({to, price});
        }
        
        // Queue for BFS: (node, cost, stops, route)
        queue<tuple<int, int, int, vector<int>>> q;
        q.push({src, 0, 0, {src}}); // Start with source, cost 0, 0 stops, and route containing just src
        
        // Keep track of visited nodes to avoid cycles
        vector<vector<bool>> visited(n, vector<bool>(budget + 1, false));
        visited[src][0] = true;
        
        // BFS
        while (!q.empty()) {
            auto [node, cost, stops, route] = q.front();
            q.pop();
            
            // If we reached the destination, return the route
            if (node == dst) {
                return {stops, route};
            }
            
            // Explore all neighbors
            for (const auto& [neighbor, price] : adj[node]) {
                int newCost = cost + price;
                
                // Check if adding this flight keeps us within budget and we haven't visited this state
                if (newCost <= budget && !visited[neighbor][newCost]) {
                    visited[neighbor][newCost] = true;
                    
                    vector<int> newRoute = route;
                    newRoute.push_back(neighbor);
                    
                    q.push({neighbor, newCost, stops + 1, newRoute});
                }
            }
        }
        
        // No valid route found
        return {-1, {}};
    }
    
    // VARIATION 3: Find the cheapest route with exactly k stops
    static int findCheapestPriceExactStops(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        // Create adjacency list: [to, price]
        vector<vector<pair<int, int>>> adj(n);
        for (const auto& flight : flights) {
            int from = flight[0];
            int to = flight[1];
            int price = flight[2];
            adj[from].push_back({to, price});
        }
        
        // Create a 2D DP table: dp[stops][node] = min cost to reach node with exactly 'stops' stops
        vector<vector<int>> dp(k + 2, vector<int>(n, INT_MAX));
        
        // Base case: Cost to reach src with 0 stops is 0
        dp[0][src] = 0;
        
        // Fill the DP table
        for (int stops = 1; stops <= k + 1; stops++) {
            for (const auto& flight : flights) {
                int from = flight[0];
                int to = flight[1];
                int price = flight[2];
                
                // If we can reach 'from' with (stops-1) stops
                if (dp[stops - 1][from] != INT_MAX) {
                    // Try to update the cost to reach 'to' with 'stops' stops
                    dp[stops][to] = min(dp[stops][to], dp[stops - 1][from] + price);
                }
            }
        }
        
        // Return the cost to reach dst with exactly k stops
        return dp[k + 1][dst] == INT_MAX ? -1 : dp[k + 1][dst];
    }
};

// Test cases
int main() {
    cout << "=== CHEAPEST FLIGHTS WITHIN K STOPS ===\n\n";
    
    // Test Case 1: Basic example
    cout << "Test Case 1: Basic example\n";
    vector<vector<int>> flights1 = {
        {0, 1, 100}, {1, 2, 100}, {2, 3, 100}, {0, 3, 500}
    };
    int n1 = 4, src1 = 0, dst1 = 3, k1 = 1;
    
    cout << "Flights: ";
    for (const auto& flight : flights1) {
        cout << "(" << flight[0] << "," << flight[1] << ",$" << flight[2] << ") ";
    }
    cout << endl;
    cout << "Source: " << src1 << ", Destination: " << dst1 << ", Max Stops: " << k1 << endl;
    
    // Find cheapest price using different approaches
    int price1_bfs = CheapestFlightsKStops::findCheapestPrice(n1, flights1, src1, dst1, k1);
    cout << "Cheapest price (BFS): " << (price1_bfs == -1 ? "No route exists" : "$" + to_string(price1_bfs)) << endl;
    
    int price1_dijkstra = CheapestFlightsKStops::findCheapestPriceDijkstra(n1, flights1, src1, dst1, k1);
    cout << "Cheapest price (Dijkstra): " << (price1_dijkstra == -1 ? "No route exists" : "$" + to_string(price1_dijkstra)) << endl;
    
    int price1_dp = CheapestFlightsKStops::findCheapestPriceDP(n1, flights1, src1, dst1, k1);
    cout << "Cheapest price (DP): " << (price1_dp == -1 ? "No route exists" : "$" + to_string(price1_dp)) << endl;
    
    // Test Case 2: No route exists
    cout << "\nTest Case 2: No route exists\n";
    vector<vector<int>> flights2 = {
        {0, 1, 100}, {1, 2, 100}
    };
    int n2 = 4, src2 = 0, dst2 = 3, k2 = 1;
    
    cout << "Flights: ";
    for (const auto& flight : flights2) {
        cout << "(" << flight[0] << "," << flight[1] << ",$" << flight[2] << ") ";
    }
    cout << endl;
    cout << "Source: " << src2 << ", Destination: " << dst2 << ", Max Stops: " << k2 << endl;
    
    int price2 = CheapestFlightsKStops::findCheapestPrice(n2, flights2, src2, dst2, k2);
    cout << "Cheapest price: " << (price2 == -1 ? "No route exists" : "$" + to_string(price2)) << endl;
    
    // Test Case 3: Exactly k stops
    cout << "\nTest Case 3: Exactly k stops\n";
    vector<vector<int>> flights3 = {
        {0, 1, 100}, {1, 2, 100}, {2, 3, 100}, {0, 3, 500}
    };
    int n3 = 4, src3 = 0, dst3 = 3, k3 = 2;
    
    cout << "Flights: ";
    for (const auto& flight : flights3) {
        cout << "(" << flight[0] << "," << flight[1] << ",$" << flight[2] << ") ";
    }
    cout << endl;
    cout << "Source: " << src3 << ", Destination: " << dst3 << ", Exact Stops: " << k3 << endl;
    
    int price3 = CheapestFlightsKStops::findCheapestPriceExactStops(n3, flights3, src3, dst3, k3);
    cout << "Cheapest price (exactly " << k3 << " stops): " 
         << (price3 == -1 ? "No route exists" : "$" + to_string(price3)) << endl;
    
    // Test Case 4: All routes within budget and stops
    cout << "\nTest Case 4: All routes within budget and stops\n";
    vector<vector<int>> flights4 = {
        {0, 1, 100}, {1, 2, 100}, {2, 3, 100}, {0, 3, 500}, {0, 2, 300}
    };
    int n4 = 4, src4 = 0, dst4 = 3, k4 = 2, budget4 = 500;
    
    cout << "Flights: ";
    for (const auto& flight : flights4) {
        cout << "(" << flight[0] << "," << flight[1] << ",$" << flight[2] << ") ";
    }
    cout << endl;
    cout << "Source: " << src4 << ", Destination: " << dst4 << ", Max Stops: " << k4 << ", Budget: $" << budget4 << endl;
    
    vector<vector<int>> routes4 = CheapestFlightsKStops::findAllRoutes(n4, flights4, src4, dst4, k4, budget4);
    cout << "All routes within budget and stops (" << routes4.size() << " routes):\n";
    for (const auto& route : routes4) {
        for (size_t i = 0; i < route.size(); i++) {
            cout << route[i];
            if (i < route.size() - 1) cout << " -> ";
        }
        cout << endl;
    }
    
    // Test Case 5: Route with minimum stops within budget
    cout << "\nTest Case 5: Route with minimum stops within budget\n";
    vector<vector<int>> flights5 = {
        {0, 1, 100}, {1, 2, 100}, {2, 3, 100}, {0, 3, 500}, {0, 2, 150}, {2, 3, 200}
    };
    int n5 = 4, src5 = 0, dst5 = 3, budget5 = 500;
    
    cout << "Flights: ";
    for (const auto& flight : flights5) {
        cout << "(" << flight[0] << "," << flight[1] << ",$" << flight[2] << ") ";
    }
    cout << endl;
    cout << "Source: " << src5 << ", Destination: " << dst5 << ", Budget: $" << budget5 << endl;
    
    auto [stops5, route5] = CheapestFlightsKStops::findMinStopsRoute(n5, flights5, src5, dst5, budget5);
    cout << "Route with minimum stops (" << stops5 << " stops): ";
    if (stops5 == -1) {
        cout << "No route exists" << endl;
    } else {
        for (size_t i = 0; i < route5.size(); i++) {
            cout << route5[i];
            if (i < route5.size() - 1) cout << " -> ";
        }
        cout << endl;
    }
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Algorithm Selection:
   - BFS: Simple and effective for small to medium graphs, handles the "at most k stops" constraint naturally
   - Dijkstra's: More efficient for large graphs, but needs modification to handle the stops constraint
   - DP: Good for understanding the problem structure, and can be more efficient for dense graphs

2. Time and Space Complexity Analysis:
   - BFS: O(E * K) time, where E is the number of flights and K is the maximum number of stops
   - Dijkstra's: O(E * K * log(E * K)) time due to the priority queue operations
   - DP: O(K * E) time, where E is the number of flights

3. Edge Cases and Handling:
   - No route exists between source and destination
   - Route exists but requires more than k stops
   - Source and destination are the same
   - Negative weight cycles (not applicable in flight pricing problems)

4. Optimization Techniques:
   - Pruning paths that exceed the best known cost
   - Using visited arrays to avoid revisiting states
   - Early termination when the destination is reached

5. Real-world Applications:
   - Flight routing systems
   - Transportation networks with constraints
   - Network routing with limited hops
   - Travel planning with budget and time constraints

COMMON MISTAKES TO AVOID:
1. Not correctly handling the "stops" constraint
2. Confusing edges with stops (k stops means k+1 edges)
3. Using regular Dijkstra's without modifications
4. Not pruning paths effectively
5. Inefficient state representation leading to duplicate work

RELATED PROBLEMS:
1. Network Delay Time
2. Path With Maximum Probability
3. Path With Minimum Effort
4. The Maze II
5. Bus Routes
*/
