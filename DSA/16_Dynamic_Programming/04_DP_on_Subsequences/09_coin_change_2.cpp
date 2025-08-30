/*
    Problem: Coin Change II (DP-22)
    
    Problem Statement:
    You are given an integer array coins representing coins of different denominations 
    and an integer amount representing a total amount of money. Return the number of 
    combinations that make up that amount. If that amount of money cannot be made up 
    by any combination of the coins, return 0.
    
    Example 1:
    Input: amount = 5, coins = [1,2,5]
    Output: 4
    Explanation: There are 4 ways to make amount 5:
    5=5
    5=2+2+1
    5=2+1+1+1
    5=1+1+1+1+1
    
    Example 2:
    Input: amount = 3, coins = [2]
    Output: 0
    Explanation: The amount of 3 cannot be made up just with coins of 2.
    
    Example 3:
    Input: amount = 10, coins = [10]
    Output: 1
    
    CONCEPT & APPROACH:
    This is an unbounded knapsack problem where we count combinations (not permutations).
    
    Key Insight:
    - Each coin can be used unlimited times (unbounded)
    - We want to count combinations, not permutations
    - Order doesn't matter: [1,2] and [2,1] are the same combination
    - To avoid counting permutations, we process coins in order
    
    Difference from Coin Change I:
    - Coin Change I: Minimize number of coins
    - Coin Change II: Count number of ways
    
    Recurrence Relation:
    dp[amount] += dp[amount - coin] for each coin
    
    Base Case:
    dp[0] = 1 (one way to make amount 0: use no coins)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Approach 1: Recursive Solution (Brute Force)
    // Time Complexity: O(amount^coins) - exponential
    // Space Complexity: O(amount) - recursion stack depth
    int changeRecursive(int amount, vector<int>& coins) {
        return changeHelper(amount, coins, 0);
    }
    
private:
    int changeHelper(int amount, vector<int>& coins, int index) {
        // Base cases
        if(amount == 0) return 1;  // Found a valid combination
        if(amount < 0 || index >= coins.size()) return 0;  // Invalid state
        
        // Two choices: include current coin or skip to next coin
        int include = changeHelper(amount - coins[index], coins, index);  // Can use same coin again
        int exclude = changeHelper(amount, coins, index + 1);  // Move to next coin
        
        return include + exclude;
    }
    
public:
    // Approach 2: Memoization (Top-Down DP)
    // Time Complexity: O(amount * coins) - each state computed once
    // Space Complexity: O(amount * coins) for memoization + O(amount) recursion stack
    int changeMemo(int amount, vector<int>& coins) {
        vector<vector<int>> memo(amount + 1, vector<int>(coins.size(), -1));
        return changeMemoHelper(amount, coins, 0, memo);
    }
    
private:
    int changeMemoHelper(int amount, vector<int>& coins, int index, vector<vector<int>>& memo) {
        // Base cases
        if(amount == 0) return 1;
        if(amount < 0 || index >= coins.size()) return 0;
        
        // Check if already computed
        if(memo[amount][index] != -1) {
            return memo[amount][index];
        }
        
        // Two choices: include current coin or skip to next coin
        int include = changeMemoHelper(amount - coins[index], coins, index, memo);
        int exclude = changeMemoHelper(amount, coins, index + 1, memo);
        
        memo[amount][index] = include + exclude;
        return memo[amount][index];
    }
    
public:
    // Approach 3: 2D Tabulation (Bottom-Up DP) - Most Intuitive
    // Time Complexity: O(amount * coins)
    // Space Complexity: O(amount * coins)
    int changeTabulation2D(int amount, vector<int>& coins) {
        int n = coins.size();
        
        // dp[i][j] = ways to make amount j using first i coins
        vector<vector<int>> dp(n + 1, vector<int>(amount + 1, 0));
        
        // Base case: one way to make amount 0 (use no coins)
        for(int i = 0; i <= n; i++) {
            dp[i][0] = 1;
        }
        
        // Fill the DP table
        for(int i = 1; i <= n; i++) {
            for(int j = 1; j <= amount; j++) {
                // Don't use current coin
                dp[i][j] = dp[i-1][j];
                
                // Use current coin if possible (can use multiple times)
                if(j >= coins[i-1]) {
                    dp[i][j] += dp[i][j - coins[i-1]];  // Note: dp[i] not dp[i-1]
                }
            }
        }
        
        return dp[n][amount];
    }
    
    // Approach 4: 1D Tabulation (Space Optimized) - Most Practical
    // Time Complexity: O(amount * coins)
    // Space Complexity: O(amount)
    int change(int amount, vector<int>& coins) {
        vector<int> dp(amount + 1, 0);
        dp[0] = 1;  // Base case: one way to make amount 0
        
        // Process each coin
        for(int coin : coins) {
            // For each amount from coin to target
            for(int j = coin; j <= amount; j++) {
                dp[j] += dp[j - coin];
            }
        }
        
        return dp[amount];
    }
    
    // Approach 5: Alternative 1D Implementation
    // Time Complexity: O(amount * coins)
    // Space Complexity: O(amount)
    int changeAlternative(int amount, vector<int>& coins) {
        vector<int> dp(amount + 1, 0);
        dp[0] = 1;
        
        // Important: Process coins first, then amounts
        // This ensures we count combinations, not permutations
        for(int coin : coins) {
            for(int i = 1; i <= amount; i++) {
                if(i >= coin) {
                    dp[i] += dp[i - coin];
                }
            }
        }
        
        return dp[amount];
    }
    
    // Approach 6: Space Optimized with Two Arrays
    // Time Complexity: O(amount * coins)
    // Space Complexity: O(amount)
    int changeTwoArrays(int amount, vector<int>& coins) {
        vector<int> prev(amount + 1, 0);
        vector<int> curr(amount + 1, 0);
        
        prev[0] = 1;  // Base case
        
        for(int coin : coins) {
            curr[0] = 1;  // Base case for current iteration
            
            for(int j = 1; j <= amount; j++) {
                curr[j] = prev[j];  // Don't use current coin
                
                if(j >= coin) {
                    curr[j] += curr[j - coin];  // Use current coin
                }
            }
            
            prev = curr;  // Move to next iteration
        }
        
        return prev[amount];
    }
    
    // Approach 7: Optimized for Large Amounts
    // Time Complexity: O(amount * coins)
    // Space Complexity: O(min(amount, max_coin))
    int changeSpaceOptimized(int amount, vector<int>& coins) {
        if(amount == 0) return 1;
        if(coins.empty()) return 0;
        
        // Sort coins for potential optimizations
        sort(coins.begin(), coins.end());
        
        vector<long long> dp(amount + 1, 0);
        dp[0] = 1;
        
        for(int coin : coins) {
            for(int j = coin; j <= amount; j++) {
                dp[j] += dp[j - coin];
            }
        }
        
        return dp[amount];
    }
    
    // Approach 8: With Combination Tracking (For Debugging)
    // Time Complexity: O(amount * coins)
    // Space Complexity: O(amount)
    pair<int, vector<vector<int>>> changeWithCombinations(int amount, vector<int>& coins) {
        vector<int> dp(amount + 1, 0);
        vector<vector<vector<int>>> combinations(amount + 1);
        
        dp[0] = 1;
        combinations[0] = {{}};  // Empty combination for amount 0
        
        for(int coin : coins) {
            for(int j = coin; j <= amount; j++) {
                if(dp[j - coin] > 0) {
                    int oldWays = dp[j];
                    dp[j] += dp[j - coin];
                    
                    // Add new combinations
                    for(auto& combo : combinations[j - coin]) {
                        vector<int> newCombo = combo;
                        newCombo.push_back(coin);
                        sort(newCombo.begin(), newCombo.end());
                        combinations[j].push_back(newCombo);
                    }
                }
            }
        }
        
        return {dp[amount], combinations[amount]};
    }
};

// Test function
void testCoinChange2() {
    Solution sol;
    
    // Test case 1: amount = 5, coins = [1,2,5]
    int amount1 = 5;
    vector<int> coins1 = {1, 2, 5};
    cout << "Test 1 - amount=5, coins=[1,2,5]:" << endl;
    cout << "Recursive: " << sol.changeRecursive(amount1, coins1) << endl;
    cout << "Memoization: " << sol.changeMemo(amount1, coins1) << endl;
    cout << "2D Tabulation: " << sol.changeTabulation2D(amount1, coins1) << endl;
    cout << "1D Tabulation: " << sol.change(amount1, coins1) << endl;
    cout << "Alternative: " << sol.changeAlternative(amount1, coins1) << endl;
    cout << "Two Arrays: " << sol.changeTwoArrays(amount1, coins1) << endl;
    
    auto result1 = sol.changeWithCombinations(amount1, coins1);
    cout << "With Combinations - Count: " << result1.first << endl;
    cout << "Combinations: ";
    for(auto& combo : result1.second) {
        cout << "[";
        for(int i = 0; i < combo.size(); i++) {
            cout << combo[i];
            if(i < combo.size() - 1) cout << ",";
        }
        cout << "] ";
    }
    cout << endl;
    cout << "Expected: 4" << endl << endl;
    
    // Test case 2: amount = 3, coins = [2]
    int amount2 = 3;
    vector<int> coins2 = {2};
    cout << "Test 2 - amount=3, coins=[2]:" << endl;
    cout << "Recursive: " << sol.changeRecursive(amount2, coins2) << endl;
    cout << "1D Tabulation: " << sol.change(amount2, coins2) << endl;
    cout << "Expected: 0" << endl << endl;
    
    // Test case 3: amount = 10, coins = [10]
    int amount3 = 10;
    vector<int> coins3 = {10};
    cout << "Test 3 - amount=10, coins=[10]:" << endl;
    cout << "1D Tabulation: " << sol.change(amount3, coins3) << endl;
    cout << "Expected: 1" << endl << endl;
    
    // Test case 4: amount = 0
    int amount4 = 0;
    vector<int> coins4 = {1, 2, 5};
    cout << "Test 4 - amount=0:" << endl;
    cout << "1D Tabulation: " << sol.change(amount4, coins4) << endl;
    cout << "Expected: 1" << endl << endl;
    
    // Test case 5: amount = 4, coins = [1,2,3]
    int amount5 = 4;
    vector<int> coins5 = {1, 2, 3};
    cout << "Test 5 - amount=4, coins=[1,2,3]:" << endl;
    cout << "1D Tabulation: " << sol.change(amount5, coins5) << endl;
    cout << "Expected: 4" << endl << endl;
    
    // Test case 6: Large amount
    int amount6 = 100;
    vector<int> coins6 = {1, 5, 10, 25};
    cout << "Test 6 - amount=100, coins=[1,5,10,25]:" << endl;
    cout << "Space Optimized: " << sol.changeSpaceOptimized(amount6, coins6) << endl;
    cout << "Expected: 242" << endl << endl;
}

int main() {
    testCoinChange2();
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
   - Space: O(amount * coins) + O(amount) - memo table + recursion stack
   - Good when not all states are visited

3. 2D Tabulation:
   - Time: O(amount * coins) - fill entire DP table
   - Space: O(amount * coins) - 2D DP table
   - Most intuitive approach for understanding

4. 1D Tabulation:
   - Time: O(amount * coins) - same computation
   - Space: O(amount) - only 1D array needed
   - Most practical approach for interviews

5. Alternative 1D:
   - Time: O(amount * coins) - same computation
   - Space: O(amount) - same space complexity
   - Emphasizes the coin-first, amount-second order

6. Two Arrays:
   - Time: O(amount * coins) - same computation
   - Space: O(amount) - using two 1D arrays
   - Alternative space optimization approach

7. Space Optimized:
   - Time: O(amount * coins) - same computation
   - Space: O(amount) - with additional optimizations
   - Best for large amounts with sorting optimization

8. With Combinations:
   - Time: O(amount * coins * combinations) - much higher due to tracking
   - Space: O(amount * combinations) - stores all combinations
   - Useful for debugging and understanding

CRITICAL INSIGHT - Combinations vs Permutations:
The key difference from other DP problems is the order of loops:
- For combinations: Process COINS first, then AMOUNTS
- For permutations: Process AMOUNTS first, then COINS

This ensures we don't count [1,2] and [2,1] as different ways.

INTERVIEW INSIGHTS:
1. This is unbounded knapsack for counting combinations
2. Key insight: coin-first loop order prevents counting permutations
3. Each coin can be used unlimited times
4. Base case: dp[0] = 1 (one way to make amount 0)
5. Recurrence: dp[j] += dp[j - coin] for each coin

PATTERN RECOGNITION:
- Unbounded knapsack pattern (unlimited use of items)
- Counting DP problem (sum up all ways)
- Combination counting (order doesn't matter)
- Bottom-up approach is more natural

RELATED PROBLEMS:
- Coin Change I (DP-20) - minimize coins instead of counting
- Count Subsets with Sum K (DP-17) - similar counting pattern
- Combination Sum IV - counts permutations instead of combinations
- Perfect Squares - similar structure with square numbers
- Climbing Stairs - similar recurrence pattern

VARIATIONS:
1. Coin Change with Limited Coins: Each coin has limited quantity
2. Coin Change with Order: Count permutations instead of combinations
3. Coin Change with Fees: Each coin usage has additional cost
4. Maximum Ways: Find maximum ways among different constraints
5. Coin Change with Exclusions: Some coins cannot be used together

OPTIMIZATION TECHNIQUES:
1. Sort coins for potential early termination
2. Use long long to prevent integer overflow
3. Early termination for impossible cases
4. Space optimization for very large amounts
5. Memoization for sparse state spaces

EDGE CASES TO CONSIDER:
1. amount = 0: Return 1 (one way: use no coins)
2. Empty coins array: Return 0 if amount > 0, else 1
3. No solution possible: Return 0
4. Single coin: Check if amount is divisible
5. All coins larger than amount: Return 0
6. Duplicate coins: Handle gracefully (doesn't affect correctness)

COMMON MISTAKES:
1. Wrong loop order (amount first, coins second) - counts permutations
2. Using dp[i-1] instead of dp[i] in unbounded version
3. Not handling base case dp[0] = 1 properly
4. Integer overflow for large number of combinations
5. Confusing with Coin Change I (minimization vs counting)

WHY COIN-FIRST LOOP ORDER WORKS:
When we process coins first:
- For coin 1: we generate all combinations using only coin 1
- For coin 2: we add coin 2 to existing combinations (which already have coin 1 processed)
- This ensures we never count [1,2] and [2,1] separately
*/
