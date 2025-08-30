/*
    Problem: Count Partitions with Given Difference (DP-18)
    
    Problem Statement:
    Given an array of integers and a target difference D, count the number of ways to 
    partition the array into two subsets such that the absolute difference between 
    their sums is equal to D.
    
    Example 1:
    Input: nums = [5,2,6,4], D = 3
    Output: 1
    Explanation: We can partition into [5,2] and [6,4]
                 Sum1 = 7, Sum2 = 10, |7-10| = 3
    
    Example 2:
    Input: nums = [1,1,2,3], D = 1
    Output: 3
    Explanation: Partitions: [1,2] & [1,3], [1,3] & [1,2], [1,1,3] & [2]
    
    CONCEPT & APPROACH:
    This problem can be reduced to the "Count Subsets with Sum K" problem.
    
    Key Insight:
    Let S1 and S2 be sums of two subsets where S1 >= S2
    - S1 + S2 = totalSum (sum of all elements)
    - S1 - S2 = D (given difference)
    
    Solving these equations:
    - S1 = (totalSum + D) / 2
    - S2 = (totalSum - D) / 2
    
    So we need to count subsets with sum = (totalSum + D) / 2
    
    Edge Cases:
    1. If (totalSum + D) is odd, no solution exists
    2. If D > totalSum, no solution exists
    3. If (totalSum + D) / 2 > totalSum, no solution exists
    
    Algorithm:
    1. Calculate totalSum
    2. Check if solution is possible
    3. Calculate target = (totalSum + D) / 2
    4. Count subsets with sum = target
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Approach 1: Recursive Solution
    // Time Complexity: O(2^n) - exponential
    // Space Complexity: O(n) - recursion stack depth
    int countPartitionsRecursive(vector<int>& nums, int D) {
        int totalSum = 0;
        for(int num : nums) {
            totalSum += num;
        }
        
        // Check if solution is possible
        if((totalSum + D) % 2 != 0 || D > totalSum) {
            return 0;
        }
        
        int target = (totalSum + D) / 2;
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
    // Time Complexity: O(n * target) where target = (totalSum + D) / 2
    // Space Complexity: O(n * target) for memoization + O(n) recursion stack
    int countPartitionsMemo(vector<int>& nums, int D) {
        int totalSum = 0;
        for(int num : nums) {
            totalSum += num;
        }
        
        // Check if solution is possible
        if((totalSum + D) % 2 != 0 || D > totalSum) {
            return 0;
        }
        
        int target = (totalSum + D) / 2;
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
    int countPartitionsTabulation(vector<int>& nums, int D) {
        int totalSum = 0;
        for(int num : nums) {
            totalSum += num;
        }
        
        // Check if solution is possible
        if((totalSum + D) % 2 != 0 || D > totalSum) {
            return 0;
        }
        
        int n = nums.size();
        int target = (totalSum + D) / 2;
        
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
    
    // Approach 4: Space Optimized DP (1D Array) - Most Practical
    // Time Complexity: O(n * target)
    // Space Complexity: O(target) - using only 1D array
    int countPartitionsSpaceOptimized(vector<int>& nums, int D) {
        int totalSum = 0;
        for(int num : nums) {
            totalSum += num;
        }
        
        // Check if solution is possible
        if((totalSum + D) % 2 != 0 || D > totalSum) {
            return 0;
        }
        
        int target = (totalSum + D) / 2;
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
    
    // Approach 5: Handling Zeros Separately
    // Time Complexity: O(n * target)
    // Space Complexity: O(target)
    int countPartitionsWithZeros(vector<int>& nums, int D) {
        int totalSum = 0;
        int zeroCount = 0;
        vector<int> nonZeroNums;
        
        for(int num : nums) {
            totalSum += num;
            if(num == 0) {
                zeroCount++;
            } else {
                nonZeroNums.push_back(num);
            }
        }
        
        // Check if solution is possible
        if((totalSum + D) % 2 != 0 || D > totalSum) {
            return 0;
        }
        
        int target = (totalSum + D) / 2;
        vector<int> dp(target + 1, 0);
        dp[0] = 1;
        
        // Process non-zero elements
        for(int num : nonZeroNums) {
            for(int j = target; j >= num; j--) {
                dp[j] += dp[j - num];
            }
        }
        
        // Each zero can be in either subset, so multiply by 2^zeroCount
        return dp[target] * (1 << zeroCount);
    }
    
    // Approach 6: Alternative Mathematical Approach
    // Time Complexity: O(n * target)
    // Space Complexity: O(target)
    int countPartitionsAlternative(vector<int>& nums, int D) {
        int totalSum = 0;
        for(int num : nums) {
            totalSum += num;
        }
        
        // Alternative: find subsets with sum = (totalSum - D) / 2
        // This gives us S2, and S1 = totalSum - S2
        if((totalSum - D) % 2 != 0 || D > totalSum || D < 0) {
            return 0;
        }
        
        int target = (totalSum - D) / 2;
        vector<int> dp(target + 1, 0);
        dp[0] = 1;
        
        for(int num : nums) {
            for(int j = target; j >= num; j--) {
                dp[j] += dp[j - num];
            }
        }
        
        return dp[target];
    }
    
    // Approach 7: Modular Arithmetic (For Large Results)
    // Time Complexity: O(n * target)
    // Space Complexity: O(target)
    int countPartitionsMod(vector<int>& nums, int D, int mod = 1000000007) {
        int totalSum = 0;
        for(int num : nums) {
            totalSum += num;
        }
        
        if((totalSum + D) % 2 != 0 || D > totalSum) {
            return 0;
        }
        
        int target = (totalSum + D) / 2;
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
void testCountPartitions() {
    Solution sol;
    
    // Test case 1: [5,2,6,4], D = 3
    vector<int> nums1 = {5, 2, 6, 4};
    int D1 = 3;
    cout << "Test 1 - [5,2,6,4], D = 3:" << endl;
    cout << "Recursive: " << sol.countPartitionsRecursive(nums1, D1) << endl;
    cout << "Memoization: " << sol.countPartitionsMemo(nums1, D1) << endl;
    cout << "Tabulation: " << sol.countPartitionsTabulation(nums1, D1) << endl;
    cout << "Space Optimized: " << sol.countPartitionsSpaceOptimized(nums1, D1) << endl;
    cout << "Alternative: " << sol.countPartitionsAlternative(nums1, D1) << endl;
    cout << "Expected: 1" << endl << endl;
    
    // Test case 2: [1,1,2,3], D = 1
    vector<int> nums2 = {1, 1, 2, 3};
    int D2 = 1;
    cout << "Test 2 - [1,1,2,3], D = 1:" << endl;
    cout << "Recursive: " << sol.countPartitionsRecursive(nums2, D2) << endl;
    cout << "Memoization: " << sol.countPartitionsMemo(nums2, D2) << endl;
    cout << "Tabulation: " << sol.countPartitionsTabulation(nums2, D2) << endl;
    cout << "Space Optimized: " << sol.countPartitionsSpaceOptimized(nums2, D2) << endl;
    cout << "Expected: 3" << endl << endl;
    
    // Test case 3: [1,1,1,1], D = 0
    vector<int> nums3 = {1, 1, 1, 1};
    int D3 = 0;
    cout << "Test 3 - [1,1,1,1], D = 0:" << endl;
    cout << "Space Optimized: " << sol.countPartitionsSpaceOptimized(nums3, D3) << endl;
    cout << "Expected: 6" << endl << endl;
    
    // Test case 4: [1,2,3], D = 0
    vector<int> nums4 = {1, 2, 3};
    int D4 = 0;
    cout << "Test 4 - [1,2,3], D = 0:" << endl;
    cout << "Space Optimized: " << sol.countPartitionsSpaceOptimized(nums4, D4) << endl;
    cout << "Expected: 0 (totalSum=6 is even, but no equal partition exists)" << endl << endl;
    
    // Test case 5: With zeros [0,0,1,1], D = 0
    vector<int> nums5 = {0, 0, 1, 1};
    int D5 = 0;
    cout << "Test 5 - [0,0,1,1], D = 0:" << endl;
    cout << "With Zeros: " << sol.countPartitionsWithZeros(nums5, D5) << endl;
    cout << "Expected: 6" << endl << endl;
    
    // Test case 6: Impossible case [1,1,1], D = 5
    vector<int> nums6 = {1, 1, 1};
    int D6 = 5;
    cout << "Test 6 - [1,1,1], D = 5:" << endl;
    cout << "Space Optimized: " << sol.countPartitionsSpaceOptimized(nums6, D6) << endl;
    cout << "Expected: 0 (impossible)" << endl << endl;
}

int main() {
    testCountPartitions();
    return 0;
}

/*
COMPLEXITY ANALYSIS:

1. Recursive Approach:
   - Time: O(2^n) - each element has 2 choices
   - Space: O(n) - recursion stack depth
   - Not suitable for large inputs due to exponential time

2. Memoization:
   - Time: O(n * target) where target = (totalSum + D) / 2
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

5. With Zeros Handling:
   - Time: O(n * target) - same computation
   - Space: O(target) - handles zeros separately
   - Important for edge cases with zeros

6. Alternative Approach:
   - Time: O(n * target) - same computation
   - Space: O(target) - uses (totalSum - D) / 2 as target
   - Shows mathematical flexibility

7. Modular Arithmetic:
   - Time: O(n * target) - same computation
   - Space: O(target) - prevents integer overflow
   - Essential for competitive programming

MATHEMATICAL INSIGHT:
Given: S1 + S2 = totalSum and S1 - S2 = D (assuming S1 >= S2)
Solving: S1 = (totalSum + D) / 2, S2 = (totalSum - D) / 2

For solution to exist:
1. (totalSum + D) must be even
2. D <= totalSum
3. D >= 0 (for absolute difference)

INTERVIEW INSIGHTS:
1. This problem reduces to counting subsets with specific sum
2. Key insight: mathematical transformation to find target sum
3. Always check feasibility conditions first
4. Handle edge cases: zeros, impossible cases
5. Space optimization is crucial for practical implementation

PATTERN RECOGNITION:
- Partition problems often reduce to subset sum problems
- Mathematical transformation: use system of equations
- When you see "difference between partitions", think about sum equations
- Counting DP: add up all possible ways

RELATED PROBLEMS:
- Count Subsets with Sum K (DP-17) - direct application
- Partition Equal Subset Sum (DP-15) - special case where D = 0
- Target Sum (DP-21) - similar mathematical transformation
- Partition Array Into Two Arrays to Minimize Sum Difference (DP-16)

EDGE CASES TO CONSIDER:
1. D = 0: Equal partition problem
2. D > totalSum: Impossible
3. (totalSum + D) is odd: Impossible
4. Array contains zeros: Handle separately
5. Empty array: Return 0 if D > 0, else 1
6. Single element: Return 1 if element == D, else 0

OPTIMIZATION TECHNIQUES:
1. Early termination for impossible cases
2. Separate handling of zeros for efficiency
3. Use smaller target between (totalSum + D)/2 and (totalSum - D)/2
4. Modular arithmetic to prevent overflow
5. Sort array for potential pruning
*/
