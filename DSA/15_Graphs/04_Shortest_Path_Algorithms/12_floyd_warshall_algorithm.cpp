/*
PROBLEM: Floyd-Warshall Algorithm
DIFFICULTY: Hard
COMPANIES: Amazon, Microsoft, Google, Facebook
LEETCODE: No direct problem, but used in various graph problems

PROBLEM STATEMENT:
The Floyd-Warshall algorithm is used to find the shortest paths between all pairs of vertices in a weighted graph. The algorithm works for both positive and negative edge weights, and can detect negative weight cycles.

Given a weighted graph with V vertices, find the shortest path between every pair of vertices. If there exists a negative weight cycle, report it.

Example:
Input: 4 vertices, edges: [(0,1,3), (0,3,5), (1,0,2), (1,2,4), (2,0,1), (2,3,2), (3,2,7)]
Output: Shortest distance matrix:
[  0,  3,  7,  5]
[  2,  0,  4,  6]
[  1,  4,  0,  2]
[  8, 11,  7,  0]

APPROACH & INTUITION:
The Floyd-Warshall algorithm uses dynamic programming to find shortest paths:
1. Initialize a distance matrix with the direct edge weights between vertices. If there's no direct edge, use infinity.
2. For each vertex k as an intermediate vertex, for each pair of vertices (i,j), check if going from i to j through k gives a shorter path:
   dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])
3. After processing all vertices as intermediates, dist[i][j] will contain the shortest path from i to j.
4. To detect negative cycles, check if any vertex has a negative distance to itself (dist[i][i] < 0).

The key insights:
1. It's an all-pairs shortest path algorithm, computing shortest paths between all pairs of vertices in a single execution.
2. It works with negative edge weights but can detect negative cycles.
3. It has a simple implementation with just three nested loops.
4. It can reconstruct the shortest paths using a path reconstruction matrix.

TIME COMPLEXITY: O(V³) where V is the number of vertices
SPACE COMPLEXITY: O(V²) for the distance matrix

SDE II INTERVIEW FOCUS:
- Understanding the dynamic programming approach to shortest paths
- Comparing Floyd-Warshall with Dijkstra's and Bellman-Ford algorithms
- Handling the case of no path between vertices
- Detecting negative cycles
- Applications in real-world scenarios

VARIATIONS:
1. Path reconstruction to find the actual shortest path between any two vertices
2. Finding the diameter of a graph (longest shortest path)
3. Transitive closure of a graph
*/

#include <bits/stdc++.h>
using namespace std;

class FloydWarshall {
public:
    // APPROACH 1: Basic Floyd-Warshall Algorithm
    static pair<vector<vector<int>>, bool> floydWarshall(int V, const vector<vector<int>>& graph) {
        // Initialize distance matrix with the given graph
        vector<vector<int>> dist = graph;
        
        // Initialize unreachable paths as INF
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (i != j && dist[i][j] == 0) {
                    dist[i][j] = INT_MAX;
                }
            }
        }
        
        // Floyd-Warshall algorithm
        for (int k = 0; k < V; k++) {
            for (int i = 0; i < V; i++) {
                for (int j = 0; j < V; j++) {
                    // If vertex k is on the shortest path from i to j, update dist[i][j]
                    if (dist[i][k] != INT_MAX && dist[k][j] != INT_MAX && 
                        dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                    }
                }
            }
        }
        
        // Check for negative cycles
        bool hasNegativeCycle = false;
        for (int i = 0; i < V; i++) {
            if (dist[i][i] < 0) {
                hasNegativeCycle = true;
                break;
            }
        }
        
        return {dist, hasNegativeCycle};
    }
    
    // APPROACH 2: Floyd-Warshall with Path Reconstruction
    static tuple<vector<vector<int>>, vector<vector<int>>, bool> floydWarshallWithPath(int V, const vector<vector<int>>& graph) {
        // Initialize distance matrix with the given graph
        vector<vector<int>> dist = graph;
        
        // Initialize path reconstruction matrix
        // next[i][j] = the next vertex on the shortest path from i to j
        vector<vector<int>> next(V, vector<int>(V, -1));
        
        // Initialize unreachable paths as INF and set up the next matrix
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (i != j && dist[i][j] == 0) {
                    dist[i][j] = INT_MAX;
                } else if (dist[i][j] != 0 && dist[i][j] != INT_MAX) {
                    next[i][j] = j; // Direct edge from i to j
                }
            }
        }
        
        // Floyd-Warshall algorithm
        for (int k = 0; k < V; k++) {
            for (int i = 0; i < V; i++) {
                for (int j = 0; j < V; j++) {
                    // If vertex k is on the shortest path from i to j, update dist[i][j]
                    if (dist[i][k] != INT_MAX && dist[k][j] != INT_MAX && 
                        dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                        next[i][j] = next[i][k]; // Update the next vertex
                    }
                }
            }
        }
        
        // Check for negative cycles
        bool hasNegativeCycle = false;
        for (int i = 0; i < V; i++) {
            if (dist[i][i] < 0) {
                hasNegativeCycle = true;
                break;
            }
        }
        
        return {dist, next, hasNegativeCycle};
    }
    
    // Function to reconstruct path from i to j using the next matrix
    static vector<int> reconstructPath(const vector<vector<int>>& next, int i, int j) {
        // If there's no path from i to j
        if (next[i][j] == -1) {
            return {};
        }
        
        // Reconstruct the path
        vector<int> path = {i};
        while (i != j) {
            i = next[i][j];
            path.push_back(i);
        }
        
        return path;
    }
    
    // APPROACH 3: Floyd-Warshall for Transitive Closure
    static vector<vector<bool>> transitiveClosureFloydWarshall(int V, const vector<vector<int>>& graph) {
        // Initialize reachability matrix
        vector<vector<bool>> reachable(V, vector<bool>(V, false));
        
        // Initialize direct reachability
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (i == j || graph[i][j] != 0) {
                    reachable[i][j] = true;
                }
            }
        }
        
        // Floyd-Warshall algorithm for transitive closure
        for (int k = 0; k < V; k++) {
            for (int i = 0; i < V; i++) {
                for (int j = 0; j < V; j++) {
                    // If j is reachable from i through k
                    reachable[i][j] = reachable[i][j] || (reachable[i][k] && reachable[k][j]);
                }
            }
        }
        
        return reachable;
    }
    
    // VARIATION 1: Find the diameter of a graph (longest shortest path)
    static int graphDiameter(int V, const vector<vector<int>>& graph) {
        // Run Floyd-Warshall to get all-pairs shortest paths
        auto [dist, hasNegativeCycle] = floydWarshall(V, graph);
        
        if (hasNegativeCycle) {
            return -1; // Diameter is undefined in graphs with negative cycles
        }
        
        // Find the maximum finite distance
        int diameter = 0;
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (dist[i][j] != INT_MAX && dist[i][j] > diameter) {
                    diameter = dist[i][j];
                }
            }
        }
        
        return diameter;
    }
    
    // VARIATION 2: Detect and report all negative cycles
    static vector<vector<int>> detectNegativeCycles(int V, const vector<vector<int>>& graph) {
        // Initialize distance matrix with the given graph
        vector<vector<int>> dist = graph;
        
        // Initialize path reconstruction matrix
        vector<vector<int>> next(V, vector<int>(V, -1));
        
        // Initialize unreachable paths as INF and set up the next matrix
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (i != j && dist[i][j] == 0) {
                    dist[i][j] = INT_MAX;
                } else if (dist[i][j] != 0 && dist[i][j] != INT_MAX) {
                    next[i][j] = j; // Direct edge from i to j
                }
            }
        }
        
        // Floyd-Warshall algorithm
        for (int k = 0; k < V; k++) {
            for (int i = 0; i < V; i++) {
                for (int j = 0; j < V; j++) {
                    // If vertex k is on the shortest path from i to j, update dist[i][j]
                    if (dist[i][k] != INT_MAX && dist[k][j] != INT_MAX && 
                        dist[i][k] + dist[k][j] < dist[i][j]) {
                        dist[i][j] = dist[i][k] + dist[k][j];
                        next[i][j] = next[i][k]; // Update the next vertex
                    }
                }
            }
        }
        
        // Find all vertices that are part of negative cycles
        vector<int> verticesInNegativeCycle;
        for (int i = 0; i < V; i++) {
            if (dist[i][i] < 0) {
                verticesInNegativeCycle.push_back(i);
            }
        }
        
        // Find all negative cycles
        vector<vector<int>> negativeCycles;
        for (int vertex : verticesInNegativeCycle) {
            // Start from vertex and follow the path until we form a cycle
            vector<bool> visited(V, false);
            vector<int> cycle;
            int current = vertex;
            
            while (!visited[current]) {
                visited[current] = true;
                cycle.push_back(current);
                current = next[current][vertex]; // Move to the next vertex in the path to vertex
                
                // If we can't reach vertex from current, break
                if (current == -1) {
                    break;
                }
            }
            
            // If we formed a cycle
            if (current != -1) {
                // Find the start of the cycle
                int startIdx = 0;
                while (startIdx < cycle.size() && cycle[startIdx] != current) {
                    startIdx++;
                }
                
                // Extract the cycle
                vector<int> negativeCycle(cycle.begin() + startIdx, cycle.end());
                
                // Add it to our list if it's not already there
                if (find(negativeCycles.begin(), negativeCycles.end(), negativeCycle) == negativeCycles.end()) {
                    negativeCycles.push_back(negativeCycle);
                }
            }
        }
        
        return negativeCycles;
    }
    
    // VARIATION 3: Minimum Cost to Convert Weights to Remove Negative Cycles
    static int minCostToRemoveNegativeCycles(int V, vector<vector<int>>& graph) {
        // The idea is to find the minimum cost to make all edge weights non-negative
        // This would remove all negative cycles
        
        int totalCost = 0;
        
        // First, find all negative edges
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (graph[i][j] < 0) {
                    // The cost to make this edge non-negative is its absolute value
                    totalCost += abs(graph[i][j]);
                    // Make the edge weight 0 (minimum non-negative value)
                    graph[i][j] = 0;
                }
            }
        }
        
        // Check if removing all negative edges is sufficient
        auto [dist, hasNegativeCycle] = floydWarshall(V, graph);
        
        if (hasNegativeCycle) {
            return -1; // It's not possible to remove all negative cycles by just making edges non-negative
        }
        
        return totalCost;
    }
};

// Test cases
int main() {
    cout << "=== FLOYD-WARSHALL ALGORITHM ===\n\n";
    
    // Test Case 1: Basic graph without negative cycles
    cout << "Test Case 1: Basic graph without negative cycles\n";
    int V1 = 4;
    vector<vector<int>> graph1 = {
        {0, 3, 0, 5},
        {2, 0, 4, 0},
        {1, 0, 0, 2},
        {0, 0, 7, 0}
    };
    
    cout << "Input graph adjacency matrix:\n";
    for (int i = 0; i < V1; i++) {
        for (int j = 0; j < V1; j++) {
            cout << setw(3) << graph1[i][j] << " ";
        }
        cout << endl;
    }
    
    auto [dist1, hasNegativeCycle1] = FloydWarshall::floydWarshall(V1, graph1);
    
    cout << "Shortest distance matrix:\n";
    for (int i = 0; i < V1; i++) {
        for (int j = 0; j < V1; j++) {
            if (dist1[i][j] == INT_MAX) {
                cout << setw(3) << "INF" << " ";
            } else {
                cout << setw(3) << dist1[i][j] << " ";
            }
        }
        cout << endl;
    }
    cout << "Has negative cycle: " << (hasNegativeCycle1 ? "Yes" : "No") << endl;
    
    // Test Case 2: Graph with a negative cycle
    cout << "\nTest Case 2: Graph with a negative cycle\n";
    int V2 = 4;
    vector<vector<int>> graph2 = {
        {0, 1, 0, 0},
        {0, 0, -1, 0},
        {0, 0, 0, -1},
        {-1, 0, 0, 0}
    };
    
    cout << "Input graph adjacency matrix:\n";
    for (int i = 0; i < V2; i++) {
        for (int j = 0; j < V2; j++) {
            cout << setw(3) << graph2[i][j] << " ";
        }
        cout << endl;
    }
    
    auto [dist2, hasNegativeCycle2] = FloydWarshall::floydWarshall(V2, graph2);
    
    cout << "Shortest distance matrix:\n";
    for (int i = 0; i < V2; i++) {
        for (int j = 0; j < V2; j++) {
            if (dist2[i][j] == INT_MAX) {
                cout << setw(3) << "INF" << " ";
            } else {
                cout << setw(3) << dist2[i][j] << " ";
            }
        }
        cout << endl;
    }
    cout << "Has negative cycle: " << (hasNegativeCycle2 ? "Yes" : "No") << endl;
    
    // Test Case 3: Path reconstruction
    cout << "\nTest Case 3: Path reconstruction\n";
    int V3 = 4;
    vector<vector<int>> graph3 = {
        {0, 3, 0, 5},
        {2, 0, 4, 0},
        {1, 0, 0, 2},
        {0, 0, 7, 0}
    };
    
    cout << "Input graph adjacency matrix (same as Test Case 1):\n";
    
    auto [dist3, next3, hasNegativeCycle3] = FloydWarshall::floydWarshallWithPath(V3, graph3);
    
    // Reconstruct path from 0 to 3
    int src3 = 0, dest3 = 3;
    vector<int> path3 = FloydWarshall::reconstructPath(next3, src3, dest3);
    
    cout << "Shortest path from " << src3 << " to " << dest3 << ": ";
    if (path3.empty()) {
        cout << "No path exists" << endl;
    } else {
        for (size_t i = 0; i < path3.size(); i++) {
            cout << path3[i];
            if (i < path3.size() - 1) cout << " -> ";
        }
        cout << endl;
    }
    
    // Test Case 4: Transitive closure
    cout << "\nTest Case 4: Transitive closure\n";
    int V4 = 4;
    vector<vector<int>> graph4 = {
        {0, 1, 0, 0},
        {0, 0, 1, 0},
        {0, 0, 0, 1},
        {0, 0, 0, 0}
    };
    
    cout << "Input graph adjacency matrix (directed acyclic graph):\n";
    for (int i = 0; i < V4; i++) {
        for (int j = 0; j < V4; j++) {
            cout << setw(3) << graph4[i][j] << " ";
        }
        cout << endl;
    }
    
    vector<vector<bool>> reachable4 = FloydWarshall::transitiveClosureFloydWarshall(V4, graph4);
    
    cout << "Transitive closure matrix:\n";
    for (int i = 0; i < V4; i++) {
        for (int j = 0; j < V4; j++) {
            cout << setw(3) << reachable4[i][j] << " ";
        }
        cout << endl;
    }
    
    // Test Case 5: Graph diameter
    cout << "\nTest Case 5: Graph diameter\n";
    int V5 = 5;
    vector<vector<int>> graph5 = {
        {0, 10, 0, 0, 0},
        {10, 0, 5, 0, 15},
        {0, 5, 0, 7, 0},
        {0, 0, 7, 0, 8},
        {0, 15, 0, 8, 0}
    };
    
    cout << "Input graph adjacency matrix (undirected graph):\n";
    for (int i = 0; i < V5; i++) {
        for (int j = 0; j < V5; j++) {
            cout << setw(3) << graph5[i][j] << " ";
        }
        cout << endl;
    }
    
    int diameter5 = FloydWarshall::graphDiameter(V5, graph5);
    cout << "Graph diameter: " << diameter5 << endl;
    
    // Test Case 6: Detect negative cycles
    cout << "\nTest Case 6: Detect negative cycles\n";
    int V6 = 4;
    vector<vector<int>> graph6 = {
        {0, 1, 0, 0},
        {0, 0, -1, 0},
        {0, 0, 0, -1},
        {-1, 0, 0, 0}
    };
    
    cout << "Input graph adjacency matrix (same as Test Case 2):\n";
    
    vector<vector<int>> negativeCycles6 = FloydWarshall::detectNegativeCycles(V6, graph6);
    
    cout << "Negative cycles detected: " << negativeCycles6.size() << endl;
    for (size_t i = 0; i < negativeCycles6.size(); i++) {
        cout << "Cycle " << (i+1) << ": ";
        for (size_t j = 0; j < negativeCycles6[i].size(); j++) {
            cout << negativeCycles6[i][j];
            if (j < negativeCycles6[i].size() - 1) cout << " -> ";
        }
        cout << " -> " << negativeCycles6[i][0] << endl;
    }
    
    // Test Case 7: Minimum cost to remove negative cycles
    cout << "\nTest Case 7: Minimum cost to remove negative cycles\n";
    int V7 = 3;
    vector<vector<int>> graph7 = {
        {0, -2, 0},
        {0, 0, -3},
        {-1, 0, 0}
    };
    
    cout << "Input graph adjacency matrix:\n";
    for (int i = 0; i < V7; i++) {
        for (int j = 0; j < V7; j++) {
            cout << setw(3) << graph7[i][j] << " ";
        }
        cout << endl;
    }
    
    int minCost7 = FloydWarshall::minCostToRemoveNegativeCycles(V7, graph7);
    cout << "Minimum cost to remove all negative cycles: " << 
            (minCost7 == -1 ? "Not possible" : to_string(minCost7)) << endl;
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:
1. Algorithm Understanding:
   - The Floyd-Warshall algorithm finds shortest paths between all pairs of vertices.
   - It works with positive and negative edge weights, but cannot handle negative cycles correctly.
   - It can detect negative cycles by checking if any vertex has a negative distance to itself.
   - The time complexity is O(V³), making it suitable for small to medium-sized graphs.

2. Implementation Details:
   - The core of the algorithm is the triple nested loop that considers each vertex as an intermediate.
   - The path reconstruction can be done using a next matrix that stores the next vertex on the shortest path.
   - Transitive closure is a special case where we only care about reachability, not distances.
   - The algorithm naturally handles disconnected graphs by leaving unreachable paths as infinity.

3. Edge Cases:
   - Handling unreachable vertices (distance remains infinity)
   - Detecting negative cycles
   - Self-loops and zero weight edges
   - Empty graphs

4. Applications:
   - Finding all-pairs shortest paths in a network
   - Computing the transitive closure of a graph
   - Finding the diameter of a graph
   - Detecting arbitrage opportunities in currency exchange
   - Solving systems of difference constraints

5. Comparison with Other Algorithms:
   - Dijkstra's: O(V * (V + E log V)) for all-pairs, but can't handle negative weights
   - Bellman-Ford: O(V²E) for all-pairs, can handle negative weights and detect negative cycles
   - Johnson's: O(VE log V) for all-pairs, combines Dijkstra's and Bellman-Ford for sparse graphs

COMMON MISTAKES TO AVOID:
1. Not initializing the distance matrix correctly (unreachable paths should be infinity)
2. Confusing the order of the loops (k must be the outermost loop)
3. Not handling potential integer overflow in the distance calculations
4. Forgetting to check for negative cycles
5. Trying to use the algorithm when negative cycles are present and expecting correct distances

RELATED PROBLEMS:
1. Find if there is a negative weight cycle in a graph
2. Find the shortest paths in a graph with no negative weight cycles
3. Find the transitive closure of a graph
