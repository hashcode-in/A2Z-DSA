#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: Maximum sum of non-adjacent elements (DP-5)
TakeUForward: https://takeuforward.org/data-structure/maximum-sum-of-non-adjacent-elements-dp-5/
LeetCode: https://leetcode.com/problems/house-robber/

CONCEPT:
Given an array of integers, find the maximum sum of elements such that no two selected elements are adjacent.
This is also known as the "House Robber" problem where you cannot rob adjacent houses.

This problem demonstrates:
1. Classic 1D DP with constraint (non-adjacent elements)
2. Choice at each element: include it or exclude it
3. State transition: dp[i] = max(dp[i-1], dp[i-2] + arr[i])
4. Space optimization from O(n) to O(1)

APPROACHES:
1. Recursive (Brute Force): Try all possibilities - O(2^n)/O(n)
2. Memoization (Top-Down DP): Cache recursive results - O(n)/O(n)
3. Tabulation (Bottom-Up DP): Build solution iteratively - O(n)/O(n)
4. Space Optimized: Only track last two states - O(n)/O(1)
*/

class Solution {
public:
    // APPROACH 1: Recursive Solution (Brute Force)
    // Time Complexity: O(2^n) - Each element has 2 choices (include or exclude)
    // Space Complexity: O(n) - Recursion stack depth
    // Reasoning: Explores all possible combinations, leading to exponential time
    int maxSumNonAdjacentRecursive(vector<int>& nums) {
        return maxSumHelper(nums, 0);
    }
    
private:
    int maxSumHelper(vector<int>& nums, int index) {
        // Base case: if we've reached the end, return 0
        if (index >= nums.size()) {
            return 0;
        }
        
        // Two choices at each element:
        // 1. Include current element + solve for index+2 (skip adjacent)
        int include = nums[index] + maxSumHelper(nums, index + 2);
        
        // 2. Exclude current element + solve for index+1
        int exclude = maxSumHelper(nums, index + 1);
        
        // Return maximum of both choices
        return max(include, exclude);
    }
    
public:
    // APPROACH 2: Memoization (Top-Down DP)
    // Time Complexity: O(n) - Each subproblem solved once
    // Space Complexity: O(n) - Memoization array + recursion stack
    // Reasoning: Caches results to avoid recomputing same subproblems
    int maxSumNonAdjacentMemoization(vector<int>& nums) {
        vector<int> memo(nums.size(), -1);
        return maxSumMemoHelper(nums, 0, memo);
    }
    
private:
    int maxSumMemoHelper(vector<int>& nums, int index, vector<int>& memo) {
        // Base case
        if (index >= nums.size()) {
            return 0;
        }
        
        // If already computed, return cached result
        if (memo[index] != -1) {
            return memo[index];
        }
        
        // Compute and cache the result
        int include = nums[index] + maxSumMemoHelper(nums, index + 2, memo);
        int exclude = maxSumMemoHelper(nums, index + 1, memo);
        
        memo[index] = max(include, exclude);
        return memo[index];
    }
    
public:
    // APPROACH 3: Tabulation (Bottom-Up DP)
    // Time Complexity: O(n) - Single pass through array
    // Space Complexity: O(n) - DP array
    // Reasoning: Build solution from base cases up to final answer
    int maxSumNonAdjacentTabulation(vector<int>& nums) {
        int n = nums.size();
        if (n == 0) return 0;
        if (n == 1) return nums[0];
        
        // dp[i] represents maximum sum from elements 0 to i (non-adjacent)
        vector<int> dp(n);
        
        // Base cases
        dp[0] = nums[0];                    // Only first element
        dp[1] = max(nums[0], nums[1]);      // Best of first two elements
        
        // Fill the DP array
        for (int i = 2; i < n; i++) {
            // Either include current element + best from non-adjacent elements
            // Or exclude current element and take best from previous elements
            dp[i] = max(nums[i] + dp[i - 2], dp[i - 1]);
        }
        
        return dp[n - 1];
    }
    
    // APPROACH 4: Space Optimized DP
    // Time Complexity: O(n) - Single pass through array
    // Space Complexity: O(1) - Only two variables needed
    // Reasoning: Only need previous two states, not entire DP array
    int maxSumNonAdjacentOptimized(vector<int>& nums) {
        int n = nums.size();
        if (n == 0) return 0;
        if (n == 1) return nums[0];
        
        // Only track two previous states
        int prev2 = nums[0];                    // dp[i-2]
        int prev1 = max(nums[0], nums[1]);      // dp[i-1]
        
        for (int i = 2; i < n; i++) {
            int current = max(nums[i] + prev2, prev1);
            prev2 = prev1;
            prev1 = current;
        }
        
        return prev1;
    }
    
    // APPROACH 5: Alternative DP formulation
    // Time Complexity: O(n) - Single pass
    // Space Complexity: O(1) - Two variables
    // Reasoning: Track "include" and "exclude" states explicitly
    int maxSumNonAdjacentAlternative(vector<int>& nums) {
        int include = 0;  // Maximum sum including current element
        int exclude = 0;  // Maximum sum excluding current element
        
        for (int num : nums) {
            int newExclude = max(include, exclude);  // Exclude current = max of prev states
            include = exclude + num;                 // Include current = prev exclude + current
            exclude = newExclude;
        }
        
        return max(include, exclude);
    }
    
    // APPROACH 6: Handle negative numbers explicitly
    // Time Complexity: O(n) - Single pass
    // Space Complexity: O(1) - Two variables
    // Reasoning: Consider that we might want to skip negative numbers
    int maxSumNonAdjacentWithNegatives(vector<int>& nums) {
        int n = nums.size();
        if (n == 0) return 0;
        if (n == 1) return max(0, nums[0]);  // Can choose to take nothing if negative
        
        int prev2 = max(0, nums[0]);
        int prev1 = max(prev2, nums[1]);
        
        for (int i = 2; i < n; i++) {
            int current = max({prev1, nums[i] + prev2, prev2});  // Include option to skip
            prev2 = prev1;
            prev1 = current;
        }
        
        return prev1;
    }
};

// Test function with comprehensive test cases
void runTests() {
    Solution solution;
    
    cout << "=== MAXIMUM SUM NON-ADJACENT ELEMENTS PROBLEM ===" << endl;
    cout << "Testing all approaches with various test cases" << endl;
    
    // Test Case 1: Basic case from TakeUForward
    vector<int> test1 = {2, 1, 4, 9};
    cout << "\nTest 1: [2, 1, 4, 9]" << endl;
    cout << "Expected: 11 (2 + 9 = 11)" << endl;
    cout << "Recursive: " << solution.maxSumNonAdjacentRecursive(test1) << endl;
    cout << "Memoization: " << solution.maxSumNonAdjacentMemoization(test1) << endl;
    cout << "Tabulation: " << solution.maxSumNonAdjacentTabulation(test1) << endl;
    cout << "Optimized: " << solution.maxSumNonAdjacentOptimized(test1) << endl;
    cout << "Alternative: " << solution.maxSumNonAdjacentAlternative(test1) << endl;
    
    // Test Case 2: House Robber example
    vector<int> test2 = {1, 2, 3, 1};
    cout << "\nTest 2: [1, 2, 3, 1]" << endl;
    cout << "Expected: 4 (1 + 3 = 4)" << endl;
    cout << "Recursive: " << solution.maxSumNonAdjacentRecursive(test2) << endl;
    cout << "Memoization: " << solution.maxSumNonAdjacentMemoization(test2) << endl;
    cout << "Tabulation: " << solution.maxSumNonAdjacentTabulation(test2) << endl;
    cout << "Optimized: " << solution.maxSumNonAdjacentOptimized(test2) << endl;
    cout << "Alternative: " << solution.maxSumNonAdjacentAlternative(test2) << endl;
    
    // Test Case 3: Another House Robber example
    vector<int> test3 = {2, 7, 9, 3, 1};
    cout << "\nTest 3: [2, 7, 9, 3, 1]" << endl;
    cout << "Expected: 12 (2 + 9 + 1 = 12)" << endl;
    cout << "Recursive: " << solution.maxSumNonAdjacentRecursive(test3) << endl;
    cout << "Memoization: " << solution.maxSumNonAdjacentMemoization(test3) << endl;
    cout << "Tabulation: " << solution.maxSumNonAdjacentTabulation(test3) << endl;
    cout << "Optimized: " << solution.maxSumNonAdjacentOptimized(test3) << endl;
    cout << "Alternative: " << solution.maxSumNonAdjacentAlternative(test3) << endl;
    
    // Test Case 4: Single element
    vector<int> test4 = {5};
    cout << "\nTest 4: [5]" << endl;
    cout << "Expected: 5" << endl;
    cout << "Tabulation: " << solution.maxSumNonAdjacentTabulation(test4) << endl;
    cout << "Optimized: " << solution.maxSumNonAdjacentOptimized(test4) << endl;
    
    // Test Case 5: Two elements
    vector<int> test5 = {1, 2};
    cout << "\nTest 5: [1, 2]" << endl;
    cout << "Expected: 2" << endl;
    cout << "Tabulation: " << solution.maxSumNonAdjacentTabulation(test5) << endl;
    cout << "Optimized: " << solution.maxSumNonAdjacentOptimized(test5) << endl;
    
    // Test Case 6: All same values
    vector<int> test6 = {5, 5, 5, 5, 5};
    cout << "\nTest 6: [5, 5, 5, 5, 5]" << endl;
    cout << "Expected: 15 (take elements at indices 0, 2, 4)" << endl;
    cout << "Optimized: " << solution.maxSumNonAdjacentOptimized(test6) << endl;
    
    // Test Case 7: Increasing values
    vector<int> test7 = {1, 2, 3, 4, 5};
    cout << "\nTest 7: [1, 2, 3, 4, 5]" << endl;
    cout << "Expected: 9 (1 + 3 + 5 = 9)" << endl;
    cout << "Optimized: " << solution.maxSumNonAdjacentOptimized(test7) << endl;
    
    // Test Case 8: With negative numbers
    vector<int> test8 = {2, -1, 4, -3, 5};
    cout << "\nTest 8: [2, -1, 4, -3, 5]" << endl;
    cout << "Expected: 7 (2 + 5 = 7)" << endl;
    cout << "Optimized: " << solution.maxSumNonAdjacentOptimized(test8) << endl;
    cout << "With Negatives: " << solution.maxSumNonAdjacentWithNegatives(test8) << endl;
    
    // Test Case 9: All negative numbers
    vector<int> test9 = {-1, -2, -3, -4};
    cout << "\nTest 9: [-1, -2, -3, -4]" << endl;
    cout << "Expected: -1 (best single element)" << endl;
    cout << "Optimized: " << solution.maxSumNonAdjacentOptimized(test9) << endl;
    cout << "With Negatives: " << solution.maxSumNonAdjacentWithNegatives(test9) << endl;
    
    // Test Case 10: Large difference
    vector<int> test10 = {2, 1, 1, 100};
    cout << "\nTest 10: [2, 1, 1, 100]" << endl;
    cout << "Expected: 102 (2 + 100 = 102)" << endl;
    cout << "Optimized: " << solution.maxSumNonAdjacentOptimized(test10) << endl;
    
    // Performance comparison for larger input
    cout << "\n=== PERFORMANCE COMPARISON ===" << endl;
    vector<int> largeTest(1000);
    for (int i = 0; i < 1000; i++) {
        largeTest[i] = rand() % 100 + 1;
    }
    
    auto start = chrono::high_resolution_clock::now();
    int result1 = solution.maxSumNonAdjacentMemoization(largeTest);
    auto end = chrono::high_resolution_clock::now();
    auto duration1 = chrono::duration_cast<chrono::microseconds>(end - start);
    
    start = chrono::high_resolution_clock::now();
    int result2 = solution.maxSumNonAdjacentOptimized(largeTest);
    end = chrono::high_resolution_clock::now();
    auto duration2 = chrono::duration_cast<chrono::microseconds>(end - start);
    
    start = chrono::high_resolution_clock::now();
    int result3 = solution.maxSumNonAdjacentAlternative(largeTest);
    end = chrono::high_resolution_clock::now();
    auto duration3 = chrono::duration_cast<chrono::microseconds>(end - start);
    
    cout << "Large test (1000 elements):" << endl;
    cout << "Memoization result: " << result1 << " (Time: " << duration1.count() << " μs)" << endl;
    cout << "Optimized result: " << result2 << " (Time: " << duration2.count() << " μs)" << endl;
    cout << "Alternative result: " << result3 << " (Time: " << duration3.count() << " μs)" << endl;
}

int main() {
    runTests();
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:

1. PROBLEM UNDERSTANDING:
   - Identify the constraint: cannot select adjacent elements
   - Recognize this as an optimization problem with choices at each element
   - Understand that we need to find maximum sum with non-adjacent constraint

2. DP PATTERN RECOGNITION:
   - This is a classic 1D DP problem
   - State: dp[i] = maximum sum from elements 0 to i (non-adjacent)
   - Transition: dp[i] = max(nums[i] + dp[i-2], dp[i-1])
   - Base cases: dp[0] = nums[0], dp[1] = max(nums[0], nums[1])

3. APPROACH EVOLUTION:
   - Start with recursive solution to understand the problem
   - Add memoization to optimize overlapping subproblems
   - Convert to tabulation for better space usage
   - Optimize space to O(1) by tracking only necessary states

4. SPACE OPTIMIZATION TECHNIQUE:
   - Identify that we only need previous two states
   - Replace DP array with two variables
   - This is a common optimization pattern in 1D DP

5. ALTERNATIVE FORMULATIONS:
   - "Include vs Exclude" state representation
   - Different ways to think about the same problem
   - Shows flexibility in DP state design

6. EDGE CASES TO CONSIDER:
   - Empty array, single element, two elements
   - All same values, increasing/decreasing sequences
   - Negative numbers (might want to skip them)
   - All negative numbers (take best single element or none)

7. REAL-WORLD APPLICATIONS:
   - House Robber problem (cannot rob adjacent houses)
   - Stock trading with cooldown period
   - Resource allocation with constraints
   - Scheduling problems with conflicts

KEY TAKEAWAYS:
- Maximum Sum Non-Adjacent is a fundamental 1D DP problem
- Demonstrates the evolution from recursion to optimized DP
- Space optimization is crucial for interview discussions
- Multiple valid formulations exist for the same problem
- Important to handle edge cases including negative numbers
- This pattern appears in many similar constraint-based optimization problems
- Always consider what happens when all elements are negative
*/
