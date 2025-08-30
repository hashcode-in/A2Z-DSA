/*
    Problem: 0/1 Knapsack Problem (DP-19)
    
    Problem Statement:
    Given weights and values of n items, put these items in a knapsack of capacity W 
    to get the maximum total value in the knapsack. Each item can be taken at most once.
    
    Example 1:
    Input: weights = [1,3,4,5], values = [1,4,5,7], W = 7
    Output: 9
    Explanation: Take items with weights 3 and 4, values 4 and 5, total value = 9
    
    Example 2:
    Input: weights = [10,20,30], values = [60,100,120], W = 50
    Output: 220
    Explanation: Take items with weights 20 and 30, values 100 and 120, total value = 220
    
    CONCEPT & APPROACH:
    This is the classic 0/1 Knapsack problem - foundation of many DP problems.
    
    Key Insight:
    - For each item, we have two choices: include it or exclude it
    - If we include it: value = values[i] + knapsack(remaining_capacity, remaining_items)
    - If we exclude it: value = knapsack(same_capacity, remaining_items)
    - Take maximum of both choices
    
    Recurrence Relation:
    dp[i][w] = max(dp[i-1][w], dp[i-1][w-weight[i-1]] + value[i-1])  if w >= weight[i-1]
    dp[i][w] = dp[i-1][w]                                             if w < weight[i-1]
    
    Base Case:
    dp[0][w] = 0 for all w (no items means 0 value)
    dp[i][0] = 0 for all i (no capacity means 0 value)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Approach 1: Recursive Solution
    // Time Complexity: O(2^n) - exponential
    // Space Complexity: O(n) - recursion stack depth
    int knapsackRecursive(vector<int>& weights, vector<int>& values, int W) {
        return knapsackHelper(weights, values, 0, W);
    }
    
private:
    int knapsackHelper(vector<int>& weights, vector<int>& values, int index, int capacity) {
        // Base case: no items left or no capacity
        if(index >= weights.size() || capacity <= 0) {
            return 0;
        }
        
        // If current item's weight exceeds capacity, skip it
        if(weights[index] > capacity) {
            return knapsackHelper(weights, values, index + 1, capacity);
        }
        
        // Two choices: include current item or exclude it
        int include = values[index] + knapsackHelper(weights, values, index + 1, capacity - weights[index]);
        int exclude = knapsackHelper(weights, values, index + 1, capacity);
        
        return max(include, exclude);
    }
    
public:
    // Approach 2: Memoization (Top-Down DP)
    // Time Complexity: O(n * W) - each state computed once
    // Space Complexity: O(n * W) for memoization + O(n) recursion stack
    int knapsackMemo(vector<int>& weights, vector<int>& values, int W) {
        vector<vector<int>> memo(weights.size(), vector<int>(W + 1, -1));
        return knapsackMemoHelper(weights, values, 0, W, memo);
    }
    
private:
    int knapsackMemoHelper(vector<int>& weights, vector<int>& values, int index, int capacity, vector<vector<int>>& memo) {
        // Base case
        if(index >= weights.size() || capacity <= 0) {
            return 0;
        }
        
        // Check if already computed
        if(memo[index][capacity] != -1) {
            return memo[index][capacity];
        }
        
        // If current item's weight exceeds capacity, skip it
        if(weights[index] > capacity) {
            memo[index][capacity] = knapsackMemoHelper(weights, values, index + 1, capacity, memo);
            return memo[index][capacity];
        }
        
        // Two choices: include or exclude current item
        int include = values[index] + knapsackMemoHelper(weights, values, index + 1, capacity - weights[index], memo);
        int exclude = knapsackMemoHelper(weights, values, index + 1, capacity, memo);
        
        memo[index][capacity] = max(include, exclude);
        return memo[index][capacity];
    }
    
public:
    // Approach 3: Tabulation (Bottom-Up DP) - Most Intuitive
    // Time Complexity: O(n * W)
    // Space Complexity: O(n * W) for DP table
    int knapsackTabulation(vector<int>& weights, vector<int>& values, int W) {
        int n = weights.size();
        
        // dp[i][w] = maximum value using first i items with capacity w
        vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));
        
        // Fill the DP table
        for(int i = 1; i <= n; i++) {
            for(int w = 1; w <= W; w++) {
                // Don't include current item
                dp[i][w] = dp[i-1][w];
                
                // Include current item if possible
                if(w >= weights[i-1]) {
                    dp[i][w] = max(dp[i][w], dp[i-1][w - weights[i-1]] + values[i-1]);
                }
            }
        }
        
        return dp[n][W];
    }
    
    // Approach 4: Space Optimized DP (1D Array) - Most Practical
    // Time Complexity: O(n * W)
    // Space Complexity: O(W) - using only 1D array
    int knapsackSpaceOptimized(vector<int>& weights, vector<int>& values, int W) {
        vector<int> dp(W + 1, 0);
        
        // Process each item
        for(int i = 0; i < weights.size(); i++) {
            // Traverse from right to left to avoid using updated values
            for(int w = W; w >= weights[i]; w--) {
                dp[w] = max(dp[w], dp[w - weights[i]] + values[i]);
            }
        }
        
        return dp[W];
    }
    
    // Approach 5: Space Optimized with Two Arrays
    // Time Complexity: O(n * W)
    // Space Complexity: O(W) - using two 1D arrays
    int knapsackTwoArrays(vector<int>& weights, vector<int>& values, int W) {
        vector<int> prev(W + 1, 0);
        vector<int> curr(W + 1, 0);
        
        for(int i = 0; i < weights.size(); i++) {
            for(int w = 0; w <= W; w++) {
                // Don't include current item
                curr[w] = prev[w];
                
                // Include current item if possible
                if(w >= weights[i]) {
                    curr[w] = max(curr[w], prev[w - weights[i]] + values[i]);
                }
            }
            prev = curr;  // Move to next iteration
        }
        
        return prev[W];
    }
    
    // Approach 6: With Item Tracking (Backtracking)
    // Time Complexity: O(n * W)
    // Space Complexity: O(n * W) for DP table
    pair<int, vector<int>> knapsackWithItems(vector<int>& weights, vector<int>& values, int W) {
        int n = weights.size();
        vector<vector<int>> dp(n + 1, vector<int>(W + 1, 0));
        
        // Fill the DP table
        for(int i = 1; i <= n; i++) {
            for(int w = 1; w <= W; w++) {
                dp[i][w] = dp[i-1][w];  // Don't include
                
                if(w >= weights[i-1]) {
                    dp[i][w] = max(dp[i][w], dp[i-1][w - weights[i-1]] + values[i-1]);
                }
            }
        }
        
        // Backtrack to find which items were selected
        vector<int> selectedItems;
        int w = W;
        for(int i = n; i > 0; i--) {
            // If value came from including current item
            if(dp[i][w] != dp[i-1][w]) {
                selectedItems.push_back(i-1);  // 0-indexed
                w -= weights[i-1];
            }
        }
        
        reverse(selectedItems.begin(), selectedItems.end());
        return {dp[n][W], selectedItems};
    }
    
    // Approach 7: Optimized for Large Weights (Value-based DP)
    // Time Complexity: O(n * sum_of_values)
    // Space Complexity: O(sum_of_values)
    // Use when W is very large but values are small
    int knapsackValueBased(vector<int>& weights, vector<int>& values, int W) {
        int totalValue = 0;
        for(int val : values) {
            totalValue += val;
        }
        
        // dp[i] = minimum weight needed to achieve value i
        vector<int> dp(totalValue + 1, INT_MAX);
        dp[0] = 0;  // 0 weight needed for 0 value
        
        for(int i = 0; i < weights.size(); i++) {
            for(int v = totalValue; v >= values[i]; v--) {
                if(dp[v - values[i]] != INT_MAX) {
                    dp[v] = min(dp[v], dp[v - values[i]] + weights[i]);
                }
            }
        }
        
        // Find maximum value achievable within weight limit
        int maxValue = 0;
        for(int v = 0; v <= totalValue; v++) {
            if(dp[v] <= W) {
                maxValue = v;
            }
        }
        
        return maxValue;
    }
};

// Test function
void testKnapsack() {
    Solution sol;
    
    // Test case 1: [1,3,4,5], [1,4,5,7], W = 7
    vector<int> weights1 = {1, 3, 4, 5};
    vector<int> values1 = {1, 4, 5, 7};
    int W1 = 7;
    cout << "Test 1 - weights=[1,3,4,5], values=[1,4,5,7], W=7:" << endl;
    cout << "Recursive: " << sol.knapsackRecursive(weights1, values1, W1) << endl;
    cout << "Memoization: " << sol.knapsackMemo(weights1, values1, W1) << endl;
    cout << "Tabulation: " << sol.knapsackTabulation(weights1, values1, W1) << endl;
    cout << "Space Optimized: " << sol.knapsackSpaceOptimized(weights1, values1, W1) << endl;
    cout << "Two Arrays: " << sol.knapsackTwoArrays(weights1, values1, W1) << endl;
    
    auto result1 = sol.knapsackWithItems(weights1, values1, W1);
    cout << "With Items - Value: " << result1.first << ", Items: ";
    for(int item : result1.second) cout << item << " ";
    cout << endl;
    cout << "Expected: 9" << endl << endl;
    
    // Test case 2: [10,20,30], [60,100,120], W = 50
    vector<int> weights2 = {10, 20, 30};
    vector<int> values2 = {60, 100, 120};
    int W2 = 50;
    cout << "Test 2 - weights=[10,20,30], values=[60,100,120], W=50:" << endl;
    cout << "Recursive: " << sol.knapsackRecursive(weights2, values2, W2) << endl;
    cout << "Memoization: " << sol.knapsackMemo(weights2, values2, W2) << endl;
    cout << "Tabulation: " << sol.knapsackTabulation(weights2, values2, W2) << endl;
    cout << "Space Optimized: " << sol.knapsackSpaceOptimized(weights2, values2, W2) << endl;
    cout << "Expected: 220" << endl << endl;
    
    // Test case 3: [2,3,4,5], [3,4,5,6], W = 5
    vector<int> weights3 = {2, 3, 4, 5};
    vector<int> values3 = {3, 4, 5, 6};
    int W3 = 5;
    cout << "Test 3 - weights=[2,3,4,5], values=[3,4,5,6], W=5:" << endl;
    cout << "Space Optimized: " << sol.knapsackSpaceOptimized(weights3, values3, W3) << endl;
    cout << "Expected: 7" << endl << endl;
    
    // Test case 4: Edge case - W = 0
    vector<int> weights4 = {1, 2, 3};
    vector<int> values4 = {1, 2, 3};
    int W4 = 0;
    cout << "Test 4 - W = 0:" << endl;
    cout << "Space Optimized: " << sol.knapsackSpaceOptimized(weights4, values4, W4) << endl;
    cout << "Expected: 0" << endl << endl;
    
    // Test case 5: All items too heavy
    vector<int> weights5 = {10, 20, 30};
    vector<int> values5 = {1, 2, 3};
    int W5 = 5;
    cout << "Test 5 - All items too heavy:" << endl;
    cout << "Space Optimized: " << sol.knapsackSpaceOptimized(weights5, values5, W5) << endl;
    cout << "Expected: 0" << endl << endl;
}

int main() {
    testKnapsack();
    return 0;
}

/*
COMPLEXITY ANALYSIS:

1. Recursive Approach:
   - Time: O(2^n) - each item has 2 choices
   - Space: O(n) - recursion stack depth
   - Not suitable for large inputs due to exponential time

2. Memoization:
   - Time: O(n * W) - each state computed once
   - Space: O(n * W) + O(n) - memo table + recursion stack
   - Good when not all states are visited

3. Tabulation:
   - Time: O(n * W) - fill entire DP table
   - Space: O(n * W) - 2D DP table
   - Most intuitive approach for understanding

4. Space Optimized:
   - Time: O(n * W) - same computation
   - Space: O(W) - only 1D array needed
   - Most practical approach for interviews

5. Two Arrays:
   - Time: O(n * W) - same computation
   - Space: O(W) - two 1D arrays
   - Alternative space optimization approach

6. With Item Tracking:
   - Time: O(n * W) - same computation + O(n) backtracking
   - Space: O(n * W) - need 2D table for backtracking
   - Useful when you need to know which items were selected

7. Value-based DP:
   - Time: O(n * sum_of_values) - alternative when W is very large
   - Space: O(sum_of_values) - based on total value instead of weight
   - Useful optimization for specific constraints

INTERVIEW INSIGHTS:
1. This is the foundation of many DP problems
2. Key pattern: for each item, choose to include or exclude
3. Space optimization: traverse from right to left
4. Backtracking: reconstruct solution from DP table
5. Alternative formulation: minimize weight for given value

PATTERN RECOGNITION:
- 0/1 choice for each element (include/exclude)
- Optimization problem (maximize value)
- Constraint satisfaction (weight limit)
- State: (current_item, remaining_capacity)

RELATED PROBLEMS:
- Subset Sum Equal to Target (DP-14) - boolean version
- Partition Equal Subset Sum (DP-15) - special case
- Count Subsets with Sum K (DP-17) - counting version
- Unbounded Knapsack - items can be used multiple times
- Fractional Knapsack - greedy approach

VARIATIONS:
1. Multiple Knapsack: Multiple knapsacks with different capacities
2. Bounded Knapsack: Each item has limited quantity
3. Unbounded Knapsack: Unlimited quantity of each item
4. Multi-dimensional Knapsack: Multiple constraints
5. Knapsack with Dependencies: Items have prerequisites

OPTIMIZATION TECHNIQUES:
1. Early termination if remaining items can't improve solution
2. Sort by value/weight ratio for better pruning
3. Use value-based DP when weights are very large
4. Branch and bound for exact solutions
5. Approximation algorithms for very large instances

EDGE CASES TO CONSIDER:
1. W = 0: Return 0
2. Empty items array: Return 0
3. All items too heavy: Return 0
4. Single item: Return value if weight <= W, else 0
5. All items have same weight: Choose highest value items
6. Negative weights/values: Modify constraints accordingly
*/
