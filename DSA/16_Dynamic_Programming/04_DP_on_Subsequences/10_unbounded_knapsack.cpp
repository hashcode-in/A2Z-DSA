/*
    Problem: Unbounded Knapsack (DP-23)
    
    Problem Statement:
    Given weights and values of n items, put these items in a knapsack of capacity W 
    to get the maximum total value in the knapsack. Each item can be taken unlimited times.
    
    Example 1:
    Input: weights = [1,3,4,5], values = [1,4,5,7], W = 8
    Output: 10
    Explanation: Take item 1 (weight=1, value=1) and item 3 (weight=4, value=5) twice
                 Total: 1*1 + 2*5 = 11. Wait, let me recalculate...
                 Actually: Take item 3 twice (weight=4*2=8, value=5*2=10)
    
    Example 2:
    Input: weights = [2,4,6], values = [1,4,6], W = 8
    Output: 8
    Explanation: Take item 1 four times (weight=2*4=8, value=1*4=4) or
                 Take item 2 twice (weight=4*2=8, value=4*2=8) - Better option
    
    CONCEPT & APPROACH:
    This is similar to 0/1 Knapsack but each item can be used unlimited times.
    
    Key Insight:
    - Each item can be used unlimited times (unbounded)
    - For each weight capacity, try all items that can fit
    - If we include an item, we can still use it again (unlike 0/1 knapsack)
    
    Difference from 0/1 Knapsack:
    - 0/1 Knapsack: Each item used at most once
    - Unbounded Knapsack: Each item can be used unlimited times
    
    Recurrence Relation:
    dp[w] = max(dp[w], dp[w - weight[i]] + value[i]) for all items i where weight[i] <= w
    
    Base Case:
    dp[0] = 0 (no value for 0 capacity)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Approach 1: Recursive Solution
    // Time Complexity: O(W^n) - exponential
    // Space Complexity: O(W) - recursion stack depth
    int unboundedKnapsackRecursive(vector<int>& weights, vector<int>& values, int W) {
        return unboundedKnapsackHelper(weights, values, W);
    }
    
private:
    int unboundedKnapsackHelper(vector<int>& weights, vector<int>& values, int capacity) {
        // Base case: no capacity left
        if(capacity <= 0) return 0;
        
        int maxValue = 0;
        
        // Try each item
        for(int i = 0; i < weights.size(); i++) {
            if(weights[i] <= capacity) {
                int value = values[i] + unboundedKnapsackHelper(weights, values, capacity - weights[i]);
                maxValue = max(maxValue, value);
            }
        }
        
        return maxValue;
    }
    
public:
    // Approach 2: Memoization (Top-Down DP)
    // Time Complexity: O(W * n) - each state computed once
    // Space Complexity: O(W) for memoization + O(W) recursion stack
    int unboundedKnapsackMemo(vector<int>& weights, vector<int>& values, int W) {
        vector<int> memo(W + 1, -1);
        return unboundedKnapsackMemoHelper(weights, values, W, memo);
    }
    
private:
    int unboundedKnapsackMemoHelper(vector<int>& weights, vector<int>& values, int capacity, vector<int>& memo) {
        // Base case
        if(capacity <= 0) return 0;
        
        // Check if already computed
        if(memo[capacity] != -1) {
            return memo[capacity];
        }
        
        int maxValue = 0;
        
        // Try each item
        for(int i = 0; i < weights.size(); i++) {
            if(weights[i] <= capacity) {
                int value = values[i] + unboundedKnapsackMemoHelper(weights, values, capacity - weights[i], memo);
                maxValue = max(maxValue, value);
            }
        }
        
        memo[capacity] = maxValue;
        return maxValue;
    }
    
public:
    // Approach 3: 1D Tabulation (Bottom-Up DP) - Most Practical
    // Time Complexity: O(W * n)
    // Space Complexity: O(W)
    int unboundedKnapsack(vector<int>& weights, vector<int>& values, int W) {
        // dp[w] = maximum value achievable with capacity w
        vector<int> dp(W + 1, 0);
        
        // For each capacity from 1 to W
        for(int w = 1; w <= W; w++) {
            // Try each item
            for(int i = 0; i < weights.size(); i++) {
                if(weights[i] <= w) {
                    dp[w] = max(dp[w], dp[w - weights[i]] + values[i]);
                }
            }
        }
        
        return dp[W];
    }
    
    // Approach 4: Alternative 1D Implementation (Item-First Loop)
    // Time Complexity: O(W * n)
    // Space Complexity: O(W)
    int unboundedKnapsackAlternative(vector<int>& weights, vector<int>& values, int W) {
        vector<int> dp(W + 1, 0);
        
        // Process each item
        for(int i = 0; i < weights.size(); i++) {
            // For each capacity from weight[i] to W
            for(int w = weights[i]; w <= W; w++) {
                dp[w] = max(dp[w], dp[w - weights[i]] + values[i]);
            }
        }
        
        return dp[W];
    }
    
    // Approach 5: 2D Tabulation (For Understanding)
    // Time Complexity: O(W * n)
    // Space Complexity: O(W * n)
    int unboundedKnapsack2D(vector<int>& weights, vector<int>& values, int W) {
        int n = weights.size();
        
        // dp[i][w] = maximum value using first i items with capacity w
        vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));
        
        // Fill the DP table
        for(int i = 1; i <= n; i++) {
            for(int w = 1; w <= W; w++) {
                // Don't include current item
                dp[i][w] = dp[i-1][w];
                
                // Include current item if possible (can use multiple times)
                if(w >= weights[i-1]) {
                    dp[i][w] = max(dp[i][w], dp[i][w - weights[i-1]] + values[i-1]);
                    // Note: dp[i] not dp[i-1] because we can use the same item again
                }
            }
        }
        
        return dp[n][W];
    }
    
    // Approach 6: With Item Tracking (Backtracking)
    // Time Complexity: O(W * n)
    // Space Complexity: O(W)
    pair<int, vector<int>> unboundedKnapsackWithItems(vector<int>& weights, vector<int>& values, int W) {
        vector<int> dp(W + 1, 0);
        vector<int> parent(W + 1, -1);  // To track which item was used
        
        for(int w = 1; w <= W; w++) {
            for(int i = 0; i < weights.size(); i++) {
                if(weights[i] <= w) {
                    int newValue = dp[w - weights[i]] + values[i];
                    if(newValue > dp[w]) {
                        dp[w] = newValue;
                        parent[w] = i;
                    }
                }
            }
        }
        
        // Reconstruct the solution
        vector<int> itemCount(weights.size(), 0);
        int w = W;
        while(w > 0 && parent[w] != -1) {
            int item = parent[w];
            itemCount[item]++;
            w -= weights[item];
        }
        
        return {dp[W], itemCount};
    }
    
    // Approach 7: Optimized with Value/Weight Ratio
    // Time Complexity: O(W * n)
    // Space Complexity: O(W)
    int unboundedKnapsackOptimized(vector<int>& weights, vector<int>& values, int W) {
        // Create items with their indices for sorting
        vector<pair<double, int>> ratios;
        for(int i = 0; i < weights.size(); i++) {
            ratios.push_back({(double)values[i] / weights[i], i});
        }
        
        // Sort by value/weight ratio in descending order
        sort(ratios.rbegin(), ratios.rend());
        
        vector<int> dp(W + 1, 0);
        
        for(int w = 1; w <= W; w++) {
            for(auto& ratio : ratios) {
                int i = ratio.second;
                if(weights[i] <= w) {
                    dp[w] = max(dp[w], dp[w - weights[i]] + values[i]);
                }
            }
        }
        
        return dp[W];
    }
    
    // Approach 8: Space Optimized for Large Weights
    // Time Complexity: O(W * n)
    // Space Complexity: O(min(W, max_weight))
    int unboundedKnapsackSpaceOptimized(vector<int>& weights, vector<int>& values, int W) {
        if(W == 0) return 0;
        
        int maxWeight = *max_element(weights.begin(), weights.end());
        int dpSize = min(W + 1, maxWeight + 1);
        
        vector<int> dp(dpSize, 0);
        
        for(int w = 1; w <= W; w++) {
            int idx = w % dpSize;
            dp[idx] = 0;
            
            for(int i = 0; i < weights.size(); i++) {
                if(weights[i] <= w) {
                    int prevIdx = (w - weights[i]) % dpSize;
                    dp[idx] = max(dp[idx], dp[prevIdx] + values[i]);
                }
            }
        }
        
        return dp[W % dpSize];
    }
};

// Test function
void testUnboundedKnapsack() {
    Solution sol;
    
    // Test case 1: weights = [1,3,4,5], values = [1,4,5,7], W = 8
    vector<int> weights1 = {1, 3, 4, 5};
    vector<int> values1 = {1, 4, 5, 7};
    int W1 = 8;
    cout << "Test 1 - weights=[1,3,4,5], values=[1,4,5,7], W=8:" << endl;
    cout << "Recursive: " << sol.unboundedKnapsackRecursive(weights1, values1, W1) << endl;
    cout << "Memoization: " << sol.unboundedKnapsackMemo(weights1, values1, W1) << endl;
    cout << "1D Tabulation: " << sol.unboundedKnapsack(weights1, values1, W1) << endl;
    cout << "Alternative: " << sol.unboundedKnapsackAlternative(weights1, values1, W1) << endl;
    cout << "2D Tabulation: " << sol.unboundedKnapsack2D(weights1, values1, W1) << endl;
    
    auto result1 = sol.unboundedKnapsackWithItems(weights1, values1, W1);
    cout << "With Items - Value: " << result1.first << ", Item counts: ";
    for(int i = 0; i < result1.second.size(); i++) {
        cout << "Item" << i << ":" << result1.second[i] << " ";
    }
    cout << endl;
    cout << "Expected: 10" << endl << endl;
    
    // Test case 2: weights = [2,4,6], values = [1,4,6], W = 8
    vector<int> weights2 = {2, 4, 6};
    vector<int> values2 = {1, 4, 6};
    int W2 = 8;
    cout << "Test 2 - weights=[2,4,6], values=[1,4,6], W=8:" << endl;
    cout << "Recursive: " << sol.unboundedKnapsackRecursive(weights2, values2, W2) << endl;
    cout << "1D Tabulation: " << sol.unboundedKnapsack(weights2, values2, W2) << endl;
    cout << "Expected: 8" << endl << endl;
    
    // Test case 3: weights = [1,4,5,7], values = [1,3,4,5], W = 10
    vector<int> weights3 = {1, 4, 5, 7};
    vector<int> values3 = {1, 3, 4, 5};
    int W3 = 10;
    cout << "Test 3 - weights=[1,4,5,7], values=[1,3,4,5], W=10:" << endl;
    cout << "1D Tabulation: " << sol.unboundedKnapsack(weights3, values3, W3) << endl;
    cout << "Optimized: " << sol.unboundedKnapsackOptimized(weights3, values3, W3) << endl;
    cout << "Expected: 10" << endl << endl;
    
    // Test case 4: Edge case - W = 0
    vector<int> weights4 = {1, 2, 3};
    vector<int> values4 = {1, 2, 3};
    int W4 = 0;
    cout << "Test 4 - W = 0:" << endl;
    cout << "1D Tabulation: " << sol.unboundedKnapsack(weights4, values4, W4) << endl;
    cout << "Expected: 0" << endl << endl;
    
    // Test case 5: Single item
    vector<int> weights5 = {3};
    vector<int> values5 = {4};
    int W5 = 10;
    cout << "Test 5 - Single item, weights=[3], values=[4], W=10:" << endl;
    cout << "1D Tabulation: " << sol.unboundedKnapsack(weights5, values5, W5) << endl;
    
    auto result5 = sol.unboundedKnapsackWithItems(weights5, values5, W5);
    cout << "With Items - Value: " << result5.first << ", Item counts: ";
    for(int i = 0; i < result5.second.size(); i++) {
        cout << "Item" << i << ":" << result5.second[i] << " ";
    }
    cout << endl;
    cout << "Expected: 12 (3 items of weight 3 each)" << endl << endl;
    
    // Test case 6: Large capacity
    vector<int> weights6 = {1, 3, 4, 5};
    vector<int> values6 = {1, 4, 5, 7};
    int W6 = 100;
    cout << "Test 6 - Large capacity W=100:" << endl;
    cout << "Space Optimized: " << sol.unboundedKnapsackSpaceOptimized(weights6, values6, W6) << endl;
    cout << "Expected: 140 (20 items of weight 5, value 7 each)" << endl << endl;
}

int main() {
    testUnboundedKnapsack();
    return 0;
}

/*
COMPLEXITY ANALYSIS:

1. Recursive Approach:
   - Time: O(W^n) - exponential, each capacity can try all items
   - Space: O(W) - recursion stack depth
   - Not suitable for large inputs due to exponential time

2. Memoization:
   - Time: O(W * n) - each state computed once
   - Space: O(W) + O(W) - memo array + recursion stack
   - Good when not all states are visited

3. 1D Tabulation:
   - Time: O(W * n) - fill entire DP array
   - Space: O(W) - only 1D array needed
   - Most practical approach for interviews

4. Alternative 1D:
   - Time: O(W * n) - same computation
   - Space: O(W) - same space complexity
   - Item-first loop order, similar to coin change

5. 2D Tabulation:
   - Time: O(W * n) - fill entire DP table
   - Space: O(W * n) - 2D DP table
   - Most intuitive for understanding the recurrence

6. With Item Tracking:
   - Time: O(W * n) - same computation + O(W) backtracking
   - Space: O(W) - DP array + parent array
   - Useful when you need to know which items were selected

7. Optimized with Ratios:
   - Time: O(W * n + n log n) - sorting + DP computation
   - Space: O(W + n) - DP array + ratios array
   - Better practical performance due to sorting

8. Space Optimized:
   - Time: O(W * n) - same computation
   - Space: O(min(W, max_weight)) - optimized for large capacities
   - Advanced optimization for memory-constrained scenarios

KEY DIFFERENCE FROM 0/1 KNAPSACK:
In 0/1 Knapsack: dp[i][w] = max(dp[i-1][w], dp[i-1][w-weight] + value)
In Unbounded:    dp[i][w] = max(dp[i-1][w], dp[i][w-weight] + value)
                                              ^^^^ Same row, not previous row

INTERVIEW INSIGHTS:
1. This is the unbounded version of the classic knapsack problem
2. Key difference: each item can be used unlimited times
3. In DP recurrence, we use dp[i] instead of dp[i-1] for the "include" case
4. Can be solved with 1D DP more naturally than 0/1 knapsack
5. Similar to coin change problems in structure

PATTERN RECOGNITION:
- Unbounded knapsack pattern (unlimited use of items)
- Optimization problem (maximize value)
- Each state depends on multiple previous states
- Bottom-up approach is more natural than top-down

RELATED PROBLEMS:
- 0/1 Knapsack (DP-19) - bounded version
- Coin Change I (DP-20) - minimize coins instead of maximize value
- Coin Change II (DP-22) - count ways instead of optimize value
- Rod Cutting Problem - classic unbounded knapsack application
- Perfect Squares - finding minimum squares to sum to n

APPLICATIONS:
1. Rod Cutting: Cut rod into pieces to maximize profit
2. Coin Change: Make amount with minimum coins
3. Resource Allocation: Allocate resources to maximize benefit
4. Cutting Stock Problem: Cut materials to minimize waste
5. Investment Portfolio: Invest in assets with unlimited quantities

OPTIMIZATION TECHNIQUES:
1. Sort items by value/weight ratio for better performance
2. Early termination when remaining capacity can't improve solution
3. Space optimization for very large capacities
4. Greedy preprocessing for dominant items
5. Branch and bound for exact solutions

EDGE CASES TO CONSIDER:
1. W = 0: Return 0
2. Empty items array: Return 0
3. All items too heavy: Return 0
4. Single item: Use as many times as possible
5. Items with 0 weight: Handle carefully (infinite value possible)
6. Negative weights/values: Modify constraints accordingly

COMMON MISTAKES:
1. Using dp[i-1] instead of dp[i] in the recurrence (bounded vs unbounded)
2. Wrong loop order in 1D implementation
3. Not handling the case where no items can fit
4. Integer overflow for large values
5. Confusing with 0/1 knapsack recurrence relation

VARIATIONS:
1. Bounded Knapsack: Each item has limited quantity
2. Multiple Knapsack: Multiple knapsacks with different capacities
3. Multi-dimensional Knapsack: Multiple constraints (weight, volume, etc.)
4. Knapsack with Dependencies: Items have prerequisites
5. Fractional Unbounded Knapsack: Items can be partially taken
*/
