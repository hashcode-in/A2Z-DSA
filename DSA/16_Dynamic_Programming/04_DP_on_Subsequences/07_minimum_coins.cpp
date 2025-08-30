/*
    Problem: Minimum Coins (DP-20) / Coin Change
    
    Problem Statement:
    Given an array of coin denominations and a target amount, find the minimum number 
    of coins needed to make up that amount. If it's not possible, return -1.
    
    Example 1:
    Input: coins = [1,3,4], amount = 6
    Output: 2
    Explanation: 6 = 3 + 3 (2 coins)
    
    Example 2:
    Input: coins = [2], amount = 3
    Output: -1
    Explanation: Cannot make amount 3 with coin 2
    
    Example 3:
    Input: coins = [1,2,5], amount = 11
    Output: 3
    Explanation: 11 = 5 + 5 + 1 (3 coins)
    
    CONCEPT & APPROACH:
    This is an unbounded knapsack variant where we want to minimize coins instead of maximize value.
    
    Key Insight:
    - Each coin can be used unlimited times (unbounded)
    - We want to minimize the number of coins, not maximize value
    - For each amount, try all possible coins and take minimum
    
    Recurrence Relation:
    dp[amount] = min(dp[amount], dp[amount - coin] + 1) for all coins <= amount
    
    Base Case:
    dp[0] = 0 (0 coins needed for amount 0)
    dp[i] = infinity for i > 0 initially (impossible to make)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Approach 1: Recursive Solution
    // Time Complexity: O(amount^coins) - exponential
    // Space Complexity: O(amount) - recursion stack depth
    int coinChangeRecursive(vector<int>& coins, int amount) {
        int result = coinChangeHelper(coins, amount);
        return result == INT_MAX ? -1 : result;
    }
    
private:
    int coinChangeHelper(vector<int>& coins, int amount) {
        // Base case
        if(amount == 0) return 0;
        if(amount < 0) return INT_MAX;
        
        int minCoins = INT_MAX;
        
        // Try each coin
        for(int coin : coins) {
            if(amount >= coin) {
                int subResult = coinChangeHelper(coins, amount - coin);
                if(subResult != INT_MAX) {
                    minCoins = min(minCoins, subResult + 1);
                }
            }
        }
        
        return minCoins;
    }
    
public:
    // Approach 2: Memoization (Top-Down DP)
    // Time Complexity: O(amount * coins) - each state computed once
    // Space Complexity: O(amount) for memoization + O(amount) recursion stack
    int coinChangeMemo(vector<int>& coins, int amount) {
        vector<int> memo(amount + 1, -1);
        int result = coinChangeMemoHelper(coins, amount, memo);
        return result == INT_MAX ? -1 : result;
    }
    
private:
    int coinChangeMemoHelper(vector<int>& coins, int amount, vector<int>& memo) {
        // Base case
        if(amount == 0) return 0;
        if(amount < 0) return INT_MAX;
        
        // Check if already computed
        if(memo[amount] != -1) {
            return memo[amount];
        }
        
        int minCoins = INT_MAX;
        
        // Try each coin
        for(int coin : coins) {
            if(amount >= coin) {
                int subResult = coinChangeMemoHelper(coins, amount - coin, memo);
                if(subResult != INT_MAX) {
                    minCoins = min(minCoins, subResult + 1);
                }
            }
        }
        
        memo[amount] = minCoins;
        return minCoins;
    }
    
public:
    // Approach 3: Tabulation (Bottom-Up DP) - Most Intuitive
    // Time Complexity: O(amount * coins)
    // Space Complexity: O(amount) for DP array
    int coinChangeTabulation(vector<int>& coins, int amount) {
        // dp[i] = minimum coins needed to make amount i
        vector<int> dp(amount + 1, INT_MAX);
        dp[0] = 0;  // Base case: 0 coins for amount 0
        
        // For each amount from 1 to target
        for(int i = 1; i <= amount; i++) {
            // Try each coin
            for(int coin : coins) {
                if(i >= coin && dp[i - coin] != INT_MAX) {
                    dp[i] = min(dp[i], dp[i - coin] + 1);
                }
            }
        }
        
        return dp[amount] == INT_MAX ? -1 : dp[amount];
    }
    
    // Approach 4: Optimized Tabulation (Early Termination)
    // Time Complexity: O(amount * coins) - but often faster in practice
    // Space Complexity: O(amount)
    int coinChangeOptimized(vector<int>& coins, int amount) {
        if(amount == 0) return 0;
        
        vector<int> dp(amount + 1, INT_MAX);
        dp[0] = 0;
        
        // Sort coins in descending order for better performance
        sort(coins.rbegin(), coins.rend());
        
        for(int i = 1; i <= amount; i++) {
            for(int coin : coins) {
                if(coin > i) continue;  // Skip if coin is too large
                if(dp[i - coin] != INT_MAX) {
                    dp[i] = min(dp[i], dp[i - coin] + 1);
                }
            }
        }
        
        return dp[amount] == INT_MAX ? -1 : dp[amount];
    }
    
    // Approach 5: BFS Solution (Alternative Perspective)
    // Time Complexity: O(amount * coins)
    // Space Complexity: O(amount) for queue and visited array
    int coinChangeBFS(vector<int>& coins, int amount) {
        if(amount == 0) return 0;
        
        vector<bool> visited(amount + 1, false);
        queue<int> q;
        q.push(0);
        visited[0] = true;
        
        int level = 0;
        
        while(!q.empty()) {
            int size = q.size();
            level++;
            
            for(int i = 0; i < size; i++) {
                int current = q.front();
                q.pop();
                
                for(int coin : coins) {
                    int next = current + coin;
                    if(next == amount) return level;
                    if(next < amount && !visited[next]) {
                        visited[next] = true;
                        q.push(next);
                    }
                }
            }
        }
        
        return -1;
    }
    
    // Approach 6: With Coin Tracking (Backtracking)
    // Time Complexity: O(amount * coins)
    // Space Complexity: O(amount)
    pair<int, vector<int>> coinChangeWithCoins(vector<int>& coins, int amount) {
        vector<int> dp(amount + 1, INT_MAX);
        vector<int> parent(amount + 1, -1);  // To track which coin was used
        dp[0] = 0;
        
        for(int i = 1; i <= amount; i++) {
            for(int coin : coins) {
                if(i >= coin && dp[i - coin] != INT_MAX) {
                    if(dp[i - coin] + 1 < dp[i]) {
                        dp[i] = dp[i - coin] + 1;
                        parent[i] = coin;
                    }
                }
            }
        }
        
        if(dp[amount] == INT_MAX) {
            return {-1, {}};
        }
        
        // Reconstruct the solution
        vector<int> result;
        int curr = amount;
        while(curr > 0) {
            result.push_back(parent[curr]);
            curr -= parent[curr];
        }
        
        return {dp[amount], result};
    }
    
    // Approach 7: Space Optimized for Large Amounts
    // Time Complexity: O(amount * coins)
    // Space Complexity: O(min(amount, max_coin_value))
    int coinChangeSpaceOptimized(vector<int>& coins, int amount) {
        if(amount == 0) return 0;
        
        int maxCoin = *max_element(coins.begin(), coins.end());
        int dpSize = min(amount + 1, maxCoin + 1);
        
        vector<int> dp(dpSize, INT_MAX);
        dp[0] = 0;
        
        for(int i = 1; i <= amount; i++) {
            int idx = i % dpSize;
            dp[idx] = INT_MAX;
            
            for(int coin : coins) {
                if(i >= coin) {
                    int prevIdx = (i - coin) % dpSize;
                    if(dp[prevIdx] != INT_MAX) {
                        dp[idx] = min(dp[idx], dp[prevIdx] + 1);
                    }
                }
            }
        }
        
        return dp[amount % dpSize] == INT_MAX ? -1 : dp[amount % dpSize];
    }
};

// Test function
void testCoinChange() {
    Solution sol;
    
    // Test case 1: [1,3,4], amount = 6
    vector<int> coins1 = {1, 3, 4};
    int amount1 = 6;
    cout << "Test 1 - coins=[1,3,4], amount=6:" << endl;
    cout << "Recursive: " << sol.coinChangeRecursive(coins1, amount1) << endl;
    cout << "Memoization: " << sol.coinChangeMemo(coins1, amount1) << endl;
    cout << "Tabulation: " << sol.coinChangeTabulation(coins1, amount1) << endl;
    cout << "Optimized: " << sol.coinChangeOptimized(coins1, amount1) << endl;
    cout << "BFS: " << sol.coinChangeBFS(coins1, amount1) << endl;
    
    auto result1 = sol.coinChangeWithCoins(coins1, amount1);
    cout << "With Coins - Count: " << result1.first << ", Coins: ";
    for(int coin : result1.second) cout << coin << " ";
    cout << endl;
    cout << "Expected: 2" << endl << endl;
    
    // Test case 2: [2], amount = 3
    vector<int> coins2 = {2};
    int amount2 = 3;
    cout << "Test 2 - coins=[2], amount=3:" << endl;
    cout << "Recursive: " << sol.coinChangeRecursive(coins2, amount2) << endl;
    cout << "Memoization: " << sol.coinChangeMemo(coins2, amount2) << endl;
    cout << "Tabulation: " << sol.coinChangeTabulation(coins2, amount2) << endl;
    cout << "BFS: " << sol.coinChangeBFS(coins2, amount2) << endl;
    cout << "Expected: -1" << endl << endl;
    
    // Test case 3: [1,2,5], amount = 11
    vector<int> coins3 = {1, 2, 5};
    int amount3 = 11;
    cout << "Test 3 - coins=[1,2,5], amount=11:" << endl;
    cout << "Tabulation: " << sol.coinChangeTabulation(coins3, amount3) << endl;
    cout << "BFS: " << sol.coinChangeBFS(coins3, amount3) << endl;
    
    auto result3 = sol.coinChangeWithCoins(coins3, amount3);
    cout << "With Coins - Count: " << result3.first << ", Coins: ";
    for(int coin : result3.second) cout << coin << " ";
    cout << endl;
    cout << "Expected: 3" << endl << endl;
    
    // Test case 4: Edge case - amount = 0
    vector<int> coins4 = {1, 2, 5};
    int amount4 = 0;
    cout << "Test 4 - amount = 0:" << endl;
    cout << "Tabulation: " << sol.coinChangeTabulation(coins4, amount4) << endl;
    cout << "Expected: 0" << endl << endl;
    
    // Test case 5: Large amount
    vector<int> coins5 = {1, 3, 4};
    int amount5 = 100;
    cout << "Test 5 - Large amount = 100:" << endl;
    cout << "Tabulation: " << sol.coinChangeTabulation(coins5, amount5) << endl;
    cout << "Expected: 25" << endl << endl;
}

int main() {
    testCoinChange();
    return 0;
}

/*
COMPLEXITY ANALYSIS:

1. Recursive Approach:
   - Time: O(amount^coins) - exponential, each amount can try all coins
   - Space: O(amount) - recursion stack depth
   - Not suitable for large inputs due to exponential time

2. Memoization:
   - Time: O(amount * coins) - each state computed once
   - Space: O(amount) + O(amount) - memo array + recursion stack
   - Good when not all states are visited

3. Tabulation:
   - Time: O(amount * coins) - fill entire DP array
   - Space: O(amount) - 1D DP array
   - Most intuitive and commonly used approach

4. Optimized Tabulation:
   - Time: O(amount * coins) - same but with early termination
   - Space: O(amount) - same space complexity
   - Better practical performance due to optimizations

5. BFS Solution:
   - Time: O(amount * coins) - similar to DP
   - Space: O(amount) - queue and visited array
   - Alternative perspective, useful for understanding

6. With Coin Tracking:
   - Time: O(amount * coins) - same computation + O(amount) backtracking
   - Space: O(amount) - DP array + parent array
   - Useful when you need to know which coins were used

7. Space Optimized:
   - Time: O(amount * coins) - same computation
   - Space: O(min(amount, max_coin)) - optimized for large amounts
   - Advanced optimization for memory-constrained scenarios

INTERVIEW INSIGHTS:
1. This is an unbounded knapsack problem (unlimited use of each coin)
2. Key difference from 0/1 knapsack: each coin can be used multiple times
3. We minimize coins instead of maximizing value
4. BFS provides an alternative perspective (shortest path)
5. Always handle the case where amount cannot be made

PATTERN RECOGNITION:
- Unbounded knapsack pattern (unlimited use of items)
- Minimization DP problem
- Each state depends on multiple previous states
- Bottom-up approach is more natural than top-down

RELATED PROBLEMS:
- 0/1 Knapsack (DP-19) - bounded version
- Coin Change II (DP-22) - counting ways instead of minimum coins
- Perfect Squares - similar structure with square numbers
- Climbing Stairs - similar recurrence pattern
- Unbounded Knapsack - generalized version

VARIATIONS:
1. Coin Change II: Count number of ways to make amount
2. Coin Change with Limited Coins: Each coin has limited quantity
3. Minimum Coins with Specific Denominations: Only certain coins allowed
4. Maximum Coins: Maximize number of coins instead of minimize
5. Coin Change with Fees: Each coin usage has additional cost

OPTIMIZATION TECHNIQUES:
1. Sort coins in descending order for better pruning
2. Early termination when impossible to improve
3. BFS for shortest path perspective
4. Space optimization for large amounts
5. Greedy approach for specific coin systems (not always optimal)

EDGE CASES TO CONSIDER:
1. amount = 0: Return 0
2. Empty coins array: Return -1 if amount > 0
3. No solution possible: Return -1
4. Single coin: Check if amount is divisible
5. All coins larger than amount: Return -1
6. Duplicate coins: Handle gracefully (doesn't affect correctness)

COMMON MISTAKES:
1. Forgetting to initialize dp array with infinity/large value
2. Not handling the case where no solution exists
3. Using wrong loop order (should be amount outer, coins inner)
4. Integer overflow when using INT_MAX
5. Not considering that each coin can be used multiple times
*/
