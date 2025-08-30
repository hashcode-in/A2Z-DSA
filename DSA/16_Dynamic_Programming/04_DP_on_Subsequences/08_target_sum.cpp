/*
    Problem: Target Sum (DP-21)
    
    Problem Statement:
    You are given an integer array nums and an integer target. You want to build an 
    expression out of nums by adding one of the symbols '+' and '-' before each integer 
    in nums and then concatenate all the integers.
    Return the number of different expressions that you can build, which evaluates to target.
    
    Example 1:
    Input: nums = [1,1,1,1,1], target = 3
    Output: 5
    Explanation: There are 5 ways to assign symbols to make the sum of nums be target 3.
    -1 + 1 + 1 + 1 + 1 = 3
    +1 - 1 + 1 + 1 + 1 = 3
    +1 + 1 - 1 + 1 + 1 = 3
    +1 + 1 + 1 - 1 + 1 = 3
    +1 + 1 + 1 + 1 - 1 = 3
    
    Example 2:
    Input: nums = [1], target = 1
    Output: 1
    
    CONCEPT & APPROACH:
    This problem can be transformed into "Count Partitions with Given Difference".
    
    Key Insight:
    - Let P be sum of numbers with '+' sign, N be sum of numbers with '-' sign
    - P + N = sum (total sum of array)
    - P - N = target (given target)
    - Solving: P = (sum + target) / 2
    - So we need to count subsets with sum = (sum + target) / 2
    
    This reduces to counting subsets with a specific sum!
    
    Alternative Approach: 2D DP with offset
    - dp[i][j] = number of ways to achieve sum j using first i elements
    - Since sum can be negative, we use offset to handle negative indices
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Approach 1: Recursive Solution (Brute Force)
    // Time Complexity: O(2^n) - exponential
    // Space Complexity: O(n) - recursion stack depth
    int findTargetSumWaysRecursive(vector<int>& nums, int target) {
        return findTargetSumHelper(nums, 0, 0, target);
    }
    
private:
    int findTargetSumHelper(vector<int>& nums, int index, int currentSum, int target) {
        // Base case: processed all numbers
        if(index == nums.size()) {
            return currentSum == target ? 1 : 0;
        }
        
        // Two choices: add or subtract current number
        int add = findTargetSumHelper(nums, index + 1, currentSum + nums[index], target);
        int subtract = findTargetSumHelper(nums, index + 1, currentSum - nums[index], target);
        
        return add + subtract;
    }
    
public:
    // Approach 2: Memoization with Offset (2D DP)
    // Time Complexity: O(n * sum) where sum is total possible range
    // Space Complexity: O(n * sum) for memoization + O(n) recursion stack
    int findTargetSumWaysMemo(vector<int>& nums, int target) {
        int sum = 0;
        for(int num : nums) {
            sum += num;
        }
        
        // Check if target is achievable
        if(target > sum || target < -sum) return 0;
        
        // Use offset to handle negative indices
        int offset = sum;
        vector<vector<int>> memo(nums.size(), vector<int>(2 * sum + 1, -1));
        return findTargetSumMemoHelper(nums, 0, 0, target, offset, memo);
    }
    
private:
    int findTargetSumMemoHelper(vector<int>& nums, int index, int currentSum, int target, int offset, vector<vector<int>>& memo) {
        // Base case
        if(index == nums.size()) {
            return currentSum == target ? 1 : 0;
        }
        
        // Check memo (use offset to handle negative indices)
        if(memo[index][currentSum + offset] != -1) {
            return memo[index][currentSum + offset];
        }
        
        // Two choices: add or subtract
        int add = findTargetSumMemoHelper(nums, index + 1, currentSum + nums[index], target, offset, memo);
        int subtract = findTargetSumMemoHelper(nums, index + 1, currentSum - nums[index], target, offset, memo);
        
        memo[index][currentSum + offset] = add + subtract;
        return memo[index][currentSum + offset];
    }
    
public:
    // Approach 3: Transform to Subset Sum Problem - Most Elegant
    // Time Complexity: O(n * sum) where sum = (total + target) / 2
    // Space Complexity: O(sum)
    int findTargetSumWaysSubsetSum(vector<int>& nums, int target) {
        int totalSum = 0;
        for(int num : nums) {
            totalSum += num;
        }
        
        // Check if transformation is possible
        if(target > totalSum || target < -totalSum || (totalSum + target) % 2 != 0) {
            return 0;
        }
        
        int subsetSum = (totalSum + target) / 2;
        return countSubsets(nums, subsetSum);
    }
    
private:
    int countSubsets(vector<int>& nums, int target) {
        vector<int> dp(target + 1, 0);
        dp[0] = 1;  // One way to make sum 0
        
        for(int num : nums) {
            // Traverse from right to left to avoid using updated values
            for(int j = target; j >= num; j--) {
                dp[j] += dp[j - num];
            }
        }
        
        return dp[target];
    }
    
public:
    // Approach 4: 2D Tabulation with Offset
    // Time Complexity: O(n * sum) where sum is total range
    // Space Complexity: O(n * sum)
    int findTargetSumWaysTabulation(vector<int>& nums, int target) {
        int sum = 0;
        for(int num : nums) {
            sum += num;
        }
        
        if(target > sum || target < -sum) return 0;
        
        int n = nums.size();
        int offset = sum;
        
        // dp[i][j] = ways to achieve sum (j - offset) using first i elements
        vector<vector<int>> dp(n + 1, vector<int>(2 * sum + 1, 0));
        dp[0][offset] = 1;  // Base case: sum 0 with 0 elements
        
        for(int i = 1; i <= n; i++) {
            for(int j = 0; j <= 2 * sum; j++) {
                // Add current number
                if(j + nums[i-1] <= 2 * sum) {
                    dp[i][j] += dp[i-1][j + nums[i-1]];
                }
                
                // Subtract current number
                if(j - nums[i-1] >= 0) {
                    dp[i][j] += dp[i-1][j - nums[i-1]];
                }
            }
        }
        
        return dp[n][target + offset];
    }
    
    // Approach 5: Space Optimized 2D DP
    // Time Complexity: O(n * sum)
    // Space Complexity: O(sum)
    int findTargetSumWaysSpaceOptimized(vector<int>& nums, int target) {
        int sum = 0;
        for(int num : nums) {
            sum += num;
        }
        
        if(target > sum || target < -sum) return 0;
        
        int offset = sum;
        vector<int> prev(2 * sum + 1, 0);
        vector<int> curr(2 * sum + 1, 0);
        
        prev[offset] = 1;  // Base case
        
        for(int num : nums) {
            fill(curr.begin(), curr.end(), 0);
            
            for(int j = 0; j <= 2 * sum; j++) {
                // Add current number
                if(j + num <= 2 * sum) {
                    curr[j] += prev[j + num];
                }
                
                // Subtract current number
                if(j - num >= 0) {
                    curr[j] += prev[j - num];
                }
            }
            
            prev = curr;
        }
        
        return prev[target + offset];
    }
    
    // Approach 6: Handling Zeros Separately (Optimization)
    // Time Complexity: O(n * sum)
    // Space Complexity: O(sum)
    int findTargetSumWaysWithZeros(vector<int>& nums, int target) {
        int zeroCount = 0;
        vector<int> nonZeroNums;
        
        for(int num : nums) {
            if(num == 0) {
                zeroCount++;
            } else {
                nonZeroNums.push_back(num);
            }
        }
        
        // Each zero can have + or - sign, so 2^zeroCount ways
        int waysWithoutZeros = findTargetSumWaysSubsetSum(nonZeroNums, target);
        return waysWithoutZeros * (1 << zeroCount);
    }
    
    // Approach 7: Mathematical Insight with Early Termination
    // Time Complexity: O(n * sum) - but often faster in practice
    // Space Complexity: O(sum)
    int findTargetSumWaysOptimized(vector<int>& nums, int target) {
        int totalSum = 0;
        for(int num : nums) {
            totalSum += num;
        }
        
        // Early termination checks
        if(target > totalSum || target < -totalSum) return 0;
        if((totalSum + target) % 2 != 0) return 0;
        
        int subsetSum = (totalSum + target) / 2;
        if(subsetSum < 0) return 0;
        
        // Count subsets with optimizations
        vector<int> dp(subsetSum + 1, 0);
        dp[0] = 1;
        
        for(int num : nums) {
            for(int j = subsetSum; j >= num; j--) {
                dp[j] += dp[j - num];
            }
        }
        
        return dp[subsetSum];
    }
};

// Test function
void testTargetSum() {
    Solution sol;
    
    // Test case 1: [1,1,1,1,1], target = 3
    vector<int> nums1 = {1, 1, 1, 1, 1};
    int target1 = 3;
    cout << "Test 1 - nums=[1,1,1,1,1], target=3:" << endl;
    cout << "Recursive: " << sol.findTargetSumWaysRecursive(nums1, target1) << endl;
    cout << "Memoization: " << sol.findTargetSumWaysMemo(nums1, target1) << endl;
    cout << "Subset Sum: " << sol.findTargetSumWaysSubsetSum(nums1, target1) << endl;
    cout << "Tabulation: " << sol.findTargetSumWaysTabulation(nums1, target1) << endl;
    cout << "Space Optimized: " << sol.findTargetSumWaysSpaceOptimized(nums1, target1) << endl;
    cout << "Optimized: " << sol.findTargetSumWaysOptimized(nums1, target1) << endl;
    cout << "Expected: 5" << endl << endl;
    
    // Test case 2: [1], target = 1
    vector<int> nums2 = {1};
    int target2 = 1;
    cout << "Test 2 - nums=[1], target=1:" << endl;
    cout << "Recursive: " << sol.findTargetSumWaysRecursive(nums2, target2) << endl;
    cout << "Subset Sum: " << sol.findTargetSumWaysSubsetSum(nums2, target2) << endl;
    cout << "Expected: 1" << endl << endl;
    
    // Test case 3: [1], target = 2
    vector<int> nums3 = {1};
    int target3 = 2;
    cout << "Test 3 - nums=[1], target=2:" << endl;
    cout << "Subset Sum: " << sol.findTargetSumWaysSubsetSum(nums3, target3) << endl;
    cout << "Expected: 0" << endl << endl;
    
    // Test case 4: [1,0], target = 1
    vector<int> nums4 = {1, 0};
    int target4 = 1;
    cout << "Test 4 - nums=[1,0], target=1:" << endl;
    cout << "Subset Sum: " << sol.findTargetSumWaysSubsetSum(nums4, target4) << endl;
    cout << "With Zeros: " << sol.findTargetSumWaysWithZeros(nums4, target4) << endl;
    cout << "Expected: 2" << endl << endl;
    
    // Test case 5: [1,1,2], target = 0
    vector<int> nums5 = {1, 1, 2};
    int target5 = 0;
    cout << "Test 5 - nums=[1,1,2], target=0:" << endl;
    cout << "Subset Sum: " << sol.findTargetSumWaysSubsetSum(nums5, target5) << endl;
    cout << "Expected: 2" << endl << endl;
    
    // Test case 6: Edge case - impossible target
    vector<int> nums6 = {1, 2};
    int target6 = 4;
    cout << "Test 6 - nums=[1,2], target=4:" << endl;
    cout << "Subset Sum: " << sol.findTargetSumWaysSubsetSum(nums6, target6) << endl;
    cout << "Expected: 0" << endl << endl;
}

int main() {
    testTargetSum();
    return 0;
}

/*
COMPLEXITY ANALYSIS:

1. Recursive Approach:
   - Time: O(2^n) - each element has 2 choices (+ or -)
   - Space: O(n) - recursion stack depth
   - Not suitable for large inputs due to exponential time

2. Memoization with Offset:
   - Time: O(n * sum) where sum is total range of possible sums
   - Space: O(n * sum) + O(n) - memo table + recursion stack
   - Handles negative sums using offset technique

3. Subset Sum Transformation:
   - Time: O(n * target_sum) where target_sum = (total + target) / 2
   - Space: O(target_sum) - most space efficient
   - Most elegant solution using mathematical transformation

4. 2D Tabulation:
   - Time: O(n * sum) - fill entire DP table
   - Space: O(n * sum) - 2D DP table
   - Direct approach without transformation

5. Space Optimized 2D:
   - Time: O(n * sum) - same computation
   - Space: O(sum) - using two 1D arrays
   - Space optimization of tabulation approach

6. With Zeros Handling:
   - Time: O(n * sum) - same as subset sum
   - Space: O(sum) - handles zeros separately for efficiency
   - Optimization for arrays with many zeros

7. Optimized Version:
   - Time: O(n * sum) - same but with early termination
   - Space: O(sum) - same space complexity
   - Best practical performance with optimizations

MATHEMATICAL TRANSFORMATION:
Let P = sum of numbers with '+' sign, N = sum of numbers with '-' sign
- P + N = total_sum (sum of all numbers)
- P - N = target (given target)
- Solving: P = (total_sum + target) / 2

So we need to count subsets with sum = (total_sum + target) / 2

INTERVIEW INSIGHTS:
1. Key insight: transform to subset sum counting problem
2. Mathematical transformation reduces complexity significantly
3. Handle edge cases: impossible targets, zeros in array
4. Offset technique for handling negative sums in 2D DP
5. Space optimization is crucial for practical implementation

PATTERN RECOGNITION:
- Assignment of signs (+/-) to elements
- Counting number of ways to achieve target
- Can be transformed to partition/subset sum problem
- Mathematical insight simplifies the problem significantly

RELATED PROBLEMS:
- Count Subsets with Sum K (DP-17) - direct application after transformation
- Count Partitions with Given Difference (DP-18) - very similar transformation
- Expression Add Operators - more complex version with operators
- Partition Equal Subset Sum (DP-15) - special case where target = 0

EDGE CASES TO CONSIDER:
1. target > sum or target < -sum: Return 0
2. (sum + target) is odd: Return 0 (impossible to partition)
3. Array contains zeros: Each zero can have + or - sign
4. Single element: Check if element equals target
5. Empty array: Return 1 if target = 0, else 0
6. All elements are zero: Return 2^n if target = 0, else 0

OPTIMIZATION TECHNIQUES:
1. Transform to subset sum problem for better complexity
2. Handle zeros separately to reduce computation
3. Early termination for impossible cases
4. Use offset technique for negative sum handling
5. Space optimization using 1D arrays

COMMON MISTAKES:
1. Not handling negative sums properly in 2D DP
2. Forgetting to check if (sum + target) is even
3. Not considering zeros in the array
4. Using wrong transformation formula
5. Integer overflow for large number of ways
*/
