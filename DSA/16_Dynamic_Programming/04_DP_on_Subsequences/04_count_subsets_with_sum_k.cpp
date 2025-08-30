/*
    Problem: Count Subsets with Sum K (DP-17)
    
    Problem Statement:
    Given an array of non-negative integers and a target sum, count the number of subsets 
    of the array whose sum is equal to the given target sum.
    
    Example 1:
    Input: nums = [1,1,2,3], target = 4
    Output: 3
    Explanation: There are 3 subsets with sum 4: [1,3], [1,3], [2,2] -> Wait, [2,2] is not valid
    Actually: [1,1,2], [1,3], [1,3] (considering different positions of 1s)
    
    Example 2:
    Input: nums = [1,2,3,3], target = 6
    Output: 3
    Explanation: [1,2,3], [1,2,3], [3,3]
    
    CONCEPT & APPROACH:
    This is a classic counting DP problem, extension of subset sum.
    
    Key Insight:
    - Instead of checking if a sum is possible, we count HOW MANY ways it's possible
    - For each element, we have two choices: include it or exclude it
    - If we include it, we add the count of ways to achieve (target - current_element)
    - If we exclude it, we add the count of ways to achieve target without this element
    
    Recurrence Relation:
    dp[i][j] = dp[i-1][j] + dp[i-1][j-nums[i-1]]  (if j >= nums[i-1])
    dp[i][j] = dp[i-1][j]                          (if j < nums[i-1])
    
    Base Case:
    dp[i][0] = 1 for all i (empty subset has sum 0)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Approach 1: Recursive Solution
    // Time Complexity: O(2^n) - exponential
    // Space Complexity: O(n) - recursion stack depth
    int countSubsetsRecursive(vector<int>& nums, int target) {
        return countSubsetsHelper(nums, 0, target);
    }
    
private:
    int countSubsetsHelper(vector<int>& nums, int index, int target) {
        // Base cases
        if(target == 0) return 1;  // Found a valid subset
        if(index >= nums.size()) return 0;  // No more elements
        if(target < 0) return 0;  // Invalid sum
        
        // Two choices: include current element or exclude it
        int include = countSubsetsHelper(nums, index + 1, target - nums[index]);
        int exclude = countSubsetsHelper(nums, index + 1, target);
        
        return include + exclude;
    }
    
public:
    // Approach 2: Memoization (Top-Down DP)
    // Time Complexity: O(n * target) - each state computed once
    // Space Complexity: O(n * target) for memoization + O(n) recursion stack
    int countSubsetsMemo(vector<int>& nums, int target) {
        vector<vector<int>> memo(nums.size(), vector<int>(target + 1, -1));
        return countSubsetsMemoHelper(nums, 0, target, memo);
    }
    
private:
    int countSubsetsMemoHelper(vector<int>& nums, int index, int target, vector<vector<int>>& memo) {
        // Base cases
        if(target == 0) return 1;
        if(index >= nums.size()) return 0;
        if(target < 0) return 0;
        
        // Check if already computed
        if(memo[index][target] != -1) {
            return memo[index][target];
        }
        
        // Two choices: include or exclude current element
        int include = countSubsetsMemoHelper(nums, index + 1, target - nums[index], memo);
        int exclude = countSubsetsMemoHelper(nums, index + 1, target, memo);
        
        memo[index][target] = include + exclude;
        return memo[index][target];
    }
    
public:
    // Approach 3: Tabulation (Bottom-Up DP) - Most Intuitive
    // Time Complexity: O(n * target)
    // Space Complexity: O(n * target) for DP table
    int countSubsetsTabulation(vector<int>& nums, int target) {
        int n = nums.size();
        
        // dp[i][j] = number of ways to achieve sum j using first i elements
        vector<vector<int>> dp(n + 1, vector<int>(target + 1, 0));
        
        // Base case: there's exactly one way to achieve sum 0 (empty subset)
        for(int i = 0; i <= n; i++) {
            dp[i][0] = 1;
        }
        
        // Fill the DP table
        for(int i = 1; i <= n; i++) {
            for(int j = 0; j <= target; j++) {
                // Don't include current element
                dp[i][j] = dp[i-1][j];
                
                // Include current element if possible
                if(j >= nums[i-1]) {
                    dp[i][j] += dp[i-1][j - nums[i-1]];
                }
            }
        }
        
        return dp[n][target];
    }
    
    // Approach 4: Space Optimized DP (1D Array)
    // Time Complexity: O(n * target)
    // Space Complexity: O(target) - using only 1D array
    int countSubsetsSpaceOptimized(vector<int>& nums, int target) {
        vector<int> dp(target + 1, 0);
        dp[0] = 1;  // Base case: one way to achieve sum 0
        
        // Process each element
        for(int num : nums) {
            // Traverse from right to left to avoid using updated values
            for(int j = target; j >= num; j--) {
                dp[j] += dp[j - num];
            }
        }
        
        return dp[target];
    }
    
    // Approach 5: Space Optimized with Two Arrays (Alternative)
    // Time Complexity: O(n * target)
    // Space Complexity: O(target) - using two 1D arrays
    int countSubsetsTwoArrays(vector<int>& nums, int target) {
        vector<int> prev(target + 1, 0);
        vector<int> curr(target + 1, 0);
        
        prev[0] = 1;  // Base case
        
        for(int i = 0; i < nums.size(); i++) {
            curr[0] = 1;  // Base case for current row
            
            for(int j = 1; j <= target; j++) {
                // Don't include current element
                curr[j] = prev[j];
                
                // Include current element if possible
                if(j >= nums[i]) {
                    curr[j] += prev[j - nums[i]];
                }
            }
            
            prev = curr;  // Move to next iteration
        }
        
        return prev[target];
    }
    
    // Approach 6: Handling Edge Cases (Zeros in Array)
    // Time Complexity: O(n * target)
    // Space Complexity: O(target)
    int countSubsetsWithZeros(vector<int>& nums, int target) {
        // Count zeros and remove them
        int zeroCount = 0;
        vector<int> nonZeroNums;
        
        for(int num : nums) {
            if(num == 0) {
                zeroCount++;
            } else {
                nonZeroNums.push_back(num);
            }
        }
        
        // Count subsets using non-zero elements
        vector<int> dp(target + 1, 0);
        dp[0] = 1;
        
        for(int num : nonZeroNums) {
            for(int j = target; j >= num; j--) {
                dp[j] += dp[j - num];
            }
        }
        
        // Each zero can be either included or excluded, so multiply by 2^zeroCount
        return dp[target] * (1 << zeroCount);
    }
    
    // Approach 7: Modular Arithmetic (For Large Results)
    // Time Complexity: O(n * target)
    // Space Complexity: O(target)
    int countSubsetsMod(vector<int>& nums, int target, int mod = 1000000007) {
        vector<long long> dp(target + 1, 0);
        dp[0] = 1;
        
        for(int num : nums) {
            for(int j = target; j >= num; j--) {
                dp[j] = (dp[j] + dp[j - num]) % mod;
            }
        }
        
        return dp[target];
    }
};

// Test function
void testCountSubsets() {
    Solution sol;
    
    // Test case 1: [1,1,2,3], target = 4
    vector<int> nums1 = {1, 1, 2, 3};
    int target1 = 4;
    cout << "Test 1 - [1,1,2,3], target = 4:" << endl;
    cout << "Recursive: " << sol.countSubsetsRecursive(nums1, target1) << endl;
    cout << "Memoization: " << sol.countSubsetsMemo(nums1, target1) << endl;
    cout << "Tabulation: " << sol.countSubsetsTabulation(nums1, target1) << endl;
    cout << "Space Optimized: " << sol.countSubsetsSpaceOptimized(nums1, target1) << endl;
    cout << "Two Arrays: " << sol.countSubsetsTwoArrays(nums1, target1) << endl;
    cout << "Expected: 3" << endl << endl;
    
    // Test case 2: [1,2,3,3], target = 6
    vector<int> nums2 = {1, 2, 3, 3};
    int target2 = 6;
    cout << "Test 2 - [1,2,3,3], target = 6:" << endl;
    cout << "Recursive: " << sol.countSubsetsRecursive(nums2, target2) << endl;
    cout << "Memoization: " << sol.countSubsetsMemo(nums2, target2) << endl;
    cout << "Tabulation: " << sol.countSubsetsTabulation(nums2, target2) << endl;
    cout << "Space Optimized: " << sol.countSubsetsSpaceOptimized(nums2, target2) << endl;
    cout << "Expected: 3" << endl << endl;
    
    // Test case 3: [1,1,1,1], target = 2
    vector<int> nums3 = {1, 1, 1, 1};
    int target3 = 2;
    cout << "Test 3 - [1,1,1,1], target = 2:" << endl;
    cout << "Space Optimized: " << sol.countSubsetsSpaceOptimized(nums3, target3) << endl;
    cout << "Expected: 6" << endl << endl;
    
    // Test case 4: [2,3,5,6,8,10], target = 10
    vector<int> nums4 = {2, 3, 5, 6, 8, 10};
    int target4 = 10;
    cout << "Test 4 - [2,3,5,6,8,10], target = 10:" << endl;
    cout << "Space Optimized: " << sol.countSubsetsSpaceOptimized(nums4, target4) << endl;
    cout << "Expected: 3" << endl << endl;
    
    // Test case 5: With zeros [0,0,1], target = 1
    vector<int> nums5 = {0, 0, 1};
    int target5 = 1;
    cout << "Test 5 - [0,0,1], target = 1:" << endl;
    cout << "With Zeros: " << sol.countSubsetsWithZeros(nums5, target5) << endl;
    cout << "Expected: 4" << endl << endl;
    
    // Test case 6: Empty target
    vector<int> nums6 = {1, 2, 3};
    int target6 = 0;
    cout << "Test 6 - [1,2,3], target = 0:" << endl;
    cout << "Space Optimized: " << sol.countSubsetsSpaceOptimized(nums6, target6) << endl;
    cout << "Expected: 1" << endl << endl;
}

int main() {
    testCountSubsets();
    return 0;
}

/*
COMPLEXITY ANALYSIS:

1. Recursive Approach:
   - Time: O(2^n) - each element has 2 choices
   - Space: O(n) - recursion stack depth
   - Not suitable for large inputs due to exponential time

2. Memoization:
   - Time: O(n * target) - each state computed once
   - Space: O(n * target) + O(n) - memo table + recursion stack
   - Good when not all states are visited

3. Tabulation:
   - Time: O(n * target) - fill entire DP table
   - Space: O(n * target) - 2D DP table
   - Most intuitive approach for understanding

4. Space Optimized:
   - Time: O(n * target) - same computation
   - Space: O(target) - only 1D array needed
   - Most practical approach for interviews

5. Two Arrays:
   - Time: O(n * target) - same computation
   - Space: O(target) - two 1D arrays
   - Alternative space optimization approach

6. With Zeros Handling:
   - Time: O(n * target) - same computation
   - Space: O(target) - handles zeros separately
   - Important for edge cases

7. Modular Arithmetic:
   - Time: O(n * target) - same computation
   - Space: O(target) - prevents integer overflow
   - Essential for competitive programming

INTERVIEW INSIGHTS:
1. This is a counting variant of subset sum problem
2. Key difference: instead of boolean, we count the number of ways
3. Recurrence: dp[i][j] = dp[i-1][j] + dp[i-1][j-nums[i-1]]
4. Space optimization: traverse from right to left
5. Handle edge cases: zeros, empty target, modular arithmetic

PATTERN RECOGNITION:
- Counting DP problems: sum up all possible ways
- 0/1 knapsack pattern: include/exclude each element
- When counting, use addition instead of OR operation
- Base case for counting: dp[0] = 1 (one way to achieve sum 0)

RELATED PROBLEMS:
- Subset Sum Equal to Target (DP-14) - boolean version
- Partition Equal Subset Sum (DP-15) - boolean version
- Target Sum (DP-21) - uses this as subroutine
- Coin Change II - counting ways to make amount
- Combination Sum IV - counting ways with repetition

EDGE CASES TO CONSIDER:
1. Target = 0: Always return 1 (empty subset)
2. Array contains zeros: Each zero doubles the count
3. Target > sum of all elements: Return 0
4. Empty array with target > 0: Return 0
5. Large results: Use modular arithmetic
6. Negative numbers: Modify approach accordingly

OPTIMIZATION TECHNIQUES:
1. Early termination if target becomes negative
2. Sort array for potential pruning
3. Use bitset for very large target values
4. Separate handling of zeros for efficiency
5. Modular arithmetic to prevent overflow
*/
