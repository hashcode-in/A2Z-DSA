/*
    Problem: Partition Equal Subset Sum (DP-15)
    
    Problem Statement:
    Given a non-empty array nums containing only positive integers, find if the array 
    can be partitioned into two subsets such that the sum of elements in both subsets is equal.
    
    Example 1:
    Input: nums = [1,5,11,5]
    Output: true
    Explanation: The array can be partitioned as [1, 5, 5] and [11].
    
    Example 2:
    Input: nums = [1,2,3,5]
    Output: false
    Explanation: The array cannot be partitioned into equal sum subsets.
    
    CONCEPT & APPROACH:
    This problem is a direct application of the "Subset Sum Equal to Target" problem.
    
    Key Insight:
    - If we can partition array into two equal subsets, then sum of each subset = totalSum/2
    - So we need to find if there exists a subset with sum = totalSum/2
    - If totalSum is odd, it's impossible to partition into two equal subsets
    
    Algorithm:
    1. Calculate total sum of array
    2. If sum is odd, return false
    3. Find if subset with sum = totalSum/2 exists (using subset sum DP)
    
    This is essentially the subset sum problem with target = totalSum/2
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Approach 1: Recursive Solution
    // Time Complexity: O(2^n) - exponential
    // Space Complexity: O(n) - recursion stack depth
    bool canPartitionRecursive(vector<int>& nums) {
        int totalSum = 0;
        for(int num : nums) {
            totalSum += num;
        }
        
        // If total sum is odd, we can't partition into two equal subsets
        if(totalSum % 2 == 1) return false;
        
        int target = totalSum / 2;
        return canPartitionHelper(nums, 0, target);
    }
    
private:
    bool canPartitionHelper(vector<int>& nums, int index, int target) {
        // Base cases
        if(target == 0) return true;  // Found subset with required sum
        if(index >= nums.size() || target < 0) return false;  // Invalid state
        
        // Two choices: include current element or exclude it
        bool include = canPartitionHelper(nums, index + 1, target - nums[index]);
        bool exclude = canPartitionHelper(nums, index + 1, target);
        
        return include || exclude;
    }
    
public:
    // Approach 2: Memoization (Top-Down DP)
    // Time Complexity: O(n * sum) where sum = totalSum/2
    // Space Complexity: O(n * sum) for memoization table + O(n) recursion stack
    bool canPartitionMemo(vector<int>& nums) {
        int totalSum = 0;
        for(int num : nums) {
            totalSum += num;
        }
        
        if(totalSum % 2 == 1) return false;
        
        int target = totalSum / 2;
        vector<vector<int>> memo(nums.size(), vector<int>(target + 1, -1));
        return canPartitionMemoHelper(nums, 0, target, memo);
    }
    
private:
    bool canPartitionMemoHelper(vector<int>& nums, int index, int target, vector<vector<int>>& memo) {
        // Base cases
        if(target == 0) return true;
        if(index >= nums.size() || target < 0) return false;
        
        // Check if already computed
        if(memo[index][target] != -1) {
            return memo[index][target];
        }
        
        // Two choices: include or exclude current element
        bool include = canPartitionMemoHelper(nums, index + 1, target - nums[index], memo);
        bool exclude = canPartitionMemoHelper(nums, index + 1, target, memo);
        
        memo[index][target] = include || exclude;
        return memo[index][target];
    }
    
public:
    // Approach 3: Tabulation (Bottom-Up DP)
    // Time Complexity: O(n * sum) where sum = totalSum/2
    // Space Complexity: O(n * sum) for DP table
    bool canPartitionTabulation(vector<int>& nums) {
        int totalSum = 0;
        for(int num : nums) {
            totalSum += num;
        }
        
        if(totalSum % 2 == 1) return false;
        
        int n = nums.size();
        int target = totalSum / 2;
        
        // dp[i][j] = true if we can achieve sum j using first i elements
        vector<vector<bool>> dp(n + 1, vector<bool>(target + 1, false));
        
        // Base case: sum 0 can always be achieved (empty subset)
        for(int i = 0; i <= n; i++) {
            dp[i][0] = true;
        }
        
        // Fill the DP table
        for(int i = 1; i <= n; i++) {
            for(int j = 1; j <= target; j++) {
                // Don't include current element
                dp[i][j] = dp[i-1][j];
                
                // Include current element if possible
                if(j >= nums[i-1]) {
                    dp[i][j] = dp[i][j] || dp[i-1][j - nums[i-1]];
                }
            }
        }
        
        return dp[n][target];
    }
    
    // Approach 4: Space Optimized DP (1D Array)
    // Time Complexity: O(n * sum) where sum = totalSum/2
    // Space Complexity: O(sum) - using only 1D array
    bool canPartitionSpaceOptimized(vector<int>& nums) {
        int totalSum = 0;
        for(int num : nums) {
            totalSum += num;
        }
        
        if(totalSum % 2 == 1) return false;
        
        int target = totalSum / 2;
        vector<bool> dp(target + 1, false);
        dp[0] = true;  // Base case: sum 0 is always possible
        
        // Process each element
        for(int num : nums) {
            // Traverse from right to left to avoid using updated values
            for(int j = target; j >= num; j--) {
                dp[j] = dp[j] || dp[j - num];
            }
        }
        
        return dp[target];
    }
    
    // Approach 5: Bitset Optimization (Most Optimized)
    // Time Complexity: O(n * sum/64) - bitwise operations are very fast
    // Space Complexity: O(sum/64) - bitset uses 1 bit per boolean
    bool canPartitionBitset(vector<int>& nums) {
        int totalSum = 0;
        for(int num : nums) {
            totalSum += num;
        }
        
        if(totalSum % 2 == 1) return false;
        
        int target = totalSum / 2;
        bitset<10001> dp;  // Assuming max sum <= 20000, so target <= 10000
        dp[0] = 1;  // Base case
        
        for(int num : nums) {
            dp |= (dp << num);  // Shift and OR operation
        }
        
        return dp[target];
    }
    
    // Approach 6: Early Termination Optimization
    // Time Complexity: O(n * sum) in worst case, but often much better
    // Space Complexity: O(sum)
    bool canPartitionOptimized(vector<int>& nums) {
        int totalSum = 0;
        for(int num : nums) {
            totalSum += num;
        }
        
        if(totalSum % 2 == 1) return false;
        
        int target = totalSum / 2;
        
        // Sort in descending order for early termination
        sort(nums.rbegin(), nums.rend());
        
        // If largest element > target, impossible
        if(nums[0] > target) return false;
        
        // If largest element == target, we found our answer
        if(nums[0] == target) return true;
        
        vector<bool> dp(target + 1, false);
        dp[0] = true;
        
        for(int num : nums) {
            for(int j = target; j >= num; j--) {
                dp[j] = dp[j] || dp[j - num];
                // Early termination if we found the target
                if(dp[target]) return true;
            }
        }
        
        return dp[target];
    }
};

// Test function
void testCanPartition() {
    Solution sol;
    
    // Test case 1: [1,5,11,5] -> true
    vector<int> nums1 = {1, 5, 11, 5};
    cout << "Test 1 - [1,5,11,5]:" << endl;
    cout << "Recursive: " << sol.canPartitionRecursive(nums1) << endl;
    cout << "Memoization: " << sol.canPartitionMemo(nums1) << endl;
    cout << "Tabulation: " << sol.canPartitionTabulation(nums1) << endl;
    cout << "Space Optimized: " << sol.canPartitionSpaceOptimized(nums1) << endl;
    cout << "Bitset: " << sol.canPartitionBitset(nums1) << endl;
    cout << "Optimized: " << sol.canPartitionOptimized(nums1) << endl;
    cout << "Expected: 1" << endl << endl;
    
    // Test case 2: [1,2,3,5] -> false
    vector<int> nums2 = {1, 2, 3, 5};
    cout << "Test 2 - [1,2,3,5]:" << endl;
    cout << "Recursive: " << sol.canPartitionRecursive(nums2) << endl;
    cout << "Memoization: " << sol.canPartitionMemo(nums2) << endl;
    cout << "Tabulation: " << sol.canPartitionTabulation(nums2) << endl;
    cout << "Space Optimized: " << sol.canPartitionSpaceOptimized(nums2) << endl;
    cout << "Bitset: " << sol.canPartitionBitset(nums2) << endl;
    cout << "Optimized: " << sol.canPartitionOptimized(nums2) << endl;
    cout << "Expected: 0" << endl << endl;
    
    // Test case 3: [1,1] -> true
    vector<int> nums3 = {1, 1};
    cout << "Test 3 - [1,1]:" << endl;
    cout << "Space Optimized: " << sol.canPartitionSpaceOptimized(nums3) << endl;
    cout << "Expected: 1" << endl << endl;
    
    // Test case 4: [1,2,5] -> false
    vector<int> nums4 = {1, 2, 5};
    cout << "Test 4 - [1,2,5]:" << endl;
    cout << "Space Optimized: " << sol.canPartitionSpaceOptimized(nums4) << endl;
    cout << "Expected: 0" << endl << endl;
    
    // Test case 5: [2,2,1,1] -> true
    vector<int> nums5 = {2, 2, 1, 1};
    cout << "Test 5 - [2,2,1,1]:" << endl;
    cout << "Space Optimized: " << sol.canPartitionSpaceOptimized(nums5) << endl;
    cout << "Expected: 1" << endl << endl;
}

int main() {
    testCanPartition();
    return 0;
}

/*
COMPLEXITY ANALYSIS:

1. Recursive Approach:
   - Time: O(2^n) - each element has 2 choices
   - Space: O(n) - recursion stack depth
   - Not suitable for large inputs due to exponential time

2. Memoization:
   - Time: O(n * sum) - each state computed once
   - Space: O(n * sum) + O(n) - memo table + recursion stack
   - Good for sparse problems where not all states are visited

3. Tabulation:
   - Time: O(n * sum) - fill entire DP table
   - Space: O(n * sum) - 2D DP table
   - Iterative approach, no recursion overhead

4. Space Optimized:
   - Time: O(n * sum) - same computation
   - Space: O(sum) - only 1D array needed
   - Most practical approach for interviews

5. Bitset Optimization:
   - Time: O(n * sum/64) - bitwise operations are very fast
   - Space: O(sum/64) - bitset uses 1 bit per boolean
   - Fastest approach but limited by bitset size

6. Early Termination:
   - Time: O(n * sum) worst case, often much better
   - Space: O(sum)
   - Practical optimizations for real-world scenarios

INTERVIEW INSIGHTS:
1. Always check if total sum is odd first - immediate return false
2. This problem reduces to subset sum with target = totalSum/2
3. Space optimization is crucial - from O(n*sum) to O(sum)
4. Bitset approach shows advanced optimization knowledge
5. Early termination shows practical problem-solving skills

PATTERN RECOGNITION:
- This is a classic 0/1 knapsack variant
- Partition problems often reduce to subset sum problems
- When you see "equal partition", think about sum/2 as target
- Space optimization technique: traverse from right to left

RELATED PROBLEMS:
- Subset Sum Equal to Target (DP-14)
- Partition Array Into Two Arrays to Minimize Sum Difference
- Last Stone Weight II
- Target Sum (can be reduced to partition problem)
*/
