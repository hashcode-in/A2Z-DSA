/*
    Problem: Partition Array Into Two Arrays to Minimize Sum Difference (DP-16)
    
    Problem Statement:
    Given an integer array nums, partition it into two (non-empty) subsets such that the 
    difference between the sum of the two subsets is minimized.
    Return the minimum possible absolute difference between the sums of the two subsets.
    
    Example 1:
    Input: nums = [1,6,11,5]
    Output: 1
    Explanation: Subset1 = [1, 5, 6], sum = 12
                 Subset2 = [11], sum = 11
                 |12 - 11| = 1
    
    Example 2:
    Input: nums = [1,2,3,4]
    Output: 0
    Explanation: Subset1 = [1, 4], sum = 5
                 Subset2 = [2, 3], sum = 5
                 |5 - 5| = 0
    
    CONCEPT & APPROACH:
    This problem is an extension of the subset sum problem.
    
    Key Insight:
    - Let S1 and S2 be sums of two subsets, where S1 + S2 = totalSum
    - We want to minimize |S1 - S2|
    - Since S2 = totalSum - S1, we want to minimize |S1 - (totalSum - S1)| = |2*S1 - totalSum|
    - To minimize this, S1 should be as close as possible to totalSum/2
    - So we need to find the largest possible S1 ≤ totalSum/2
    
    Algorithm:
    1. Calculate total sum
    2. Find all possible subset sums ≤ totalSum/2 using DP
    3. Find the largest possible sum ≤ totalSum/2
    4. Return totalSum - 2 * largestPossibleSum
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Approach 1: Recursive Solution
    // Time Complexity: O(2^n) - exponential
    // Space Complexity: O(n) - recursion stack depth
    int minimumDifferenceRecursive(vector<int>& nums) {
        int totalSum = 0;
        for(int num : nums) {
            totalSum += num;
        }
        
        int target = totalSum / 2;
        int closestSum = findClosestSum(nums, 0, 0, target);
        return totalSum - 2 * closestSum;
    }
    
private:
    int findClosestSum(vector<int>& nums, int index, int currentSum, int target) {
        // Base case
        if(index >= nums.size()) {
            return currentSum <= target ? currentSum : 0;
        }
        
        // Two choices: include or exclude current element
        int include = 0, exclude = 0;
        
        // Include current element if it doesn't exceed target
        if(currentSum + nums[index] <= target) {
            include = findClosestSum(nums, index + 1, currentSum + nums[index], target);
        }
        
        // Exclude current element
        exclude = findClosestSum(nums, index + 1, currentSum, target);
        
        return max(include, exclude);
    }
    
public:
    // Approach 2: Memoization (Top-Down DP)
    // Time Complexity: O(n * sum) where sum = totalSum/2
    // Space Complexity: O(n * sum) for memoization + O(n) recursion stack
    int minimumDifferenceMemo(vector<int>& nums) {
        int totalSum = 0;
        for(int num : nums) {
            totalSum += num;
        }
        
        int target = totalSum / 2;
        vector<vector<int>> memo(nums.size(), vector<int>(target + 1, -1));
        int closestSum = findClosestSumMemo(nums, 0, 0, target, memo);
        return totalSum - 2 * closestSum;
    }
    
private:
    int findClosestSumMemo(vector<int>& nums, int index, int currentSum, int target, vector<vector<int>>& memo) {
        // Base case
        if(index >= nums.size()) {
            return currentSum <= target ? currentSum : 0;
        }
        
        // Check memo
        if(currentSum <= target && memo[index][currentSum] != -1) {
            return memo[index][currentSum];
        }
        
        int include = 0, exclude = 0;
        
        // Include current element if possible
        if(currentSum + nums[index] <= target) {
            include = findClosestSumMemo(nums, index + 1, currentSum + nums[index], target, memo);
        }
        
        // Exclude current element
        exclude = findClosestSumMemo(nums, index + 1, currentSum, target, memo);
        
        int result = max(include, exclude);
        if(currentSum <= target) {
            memo[index][currentSum] = result;
        }
        return result;
    }
    
public:
    // Approach 3: Tabulation (Bottom-Up DP) - Most Intuitive
    // Time Complexity: O(n * sum) where sum = totalSum/2
    // Space Complexity: O(n * sum) for DP table
    int minimumDifferenceTabulation(vector<int>& nums) {
        int totalSum = 0;
        for(int num : nums) {
            totalSum += num;
        }
        
        int n = nums.size();
        int target = totalSum / 2;
        
        // dp[i][j] = true if sum j is possible using first i elements
        vector<vector<bool>> dp(n + 1, vector<bool>(target + 1, false));
        
        // Base case: sum 0 is always possible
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
        
        // Find the largest sum ≤ target that is achievable
        int closestSum = 0;
        for(int j = target; j >= 0; j--) {
            if(dp[n][j]) {
                closestSum = j;
                break;
            }
        }
        
        return totalSum - 2 * closestSum;
    }
    
    // Approach 4: Space Optimized DP (1D Array)
    // Time Complexity: O(n * sum) where sum = totalSum/2
    // Space Complexity: O(sum) - using only 1D array
    int minimumDifferenceSpaceOptimized(vector<int>& nums) {
        int totalSum = 0;
        for(int num : nums) {
            totalSum += num;
        }
        
        int target = totalSum / 2;
        vector<bool> dp(target + 1, false);
        dp[0] = true;  // Base case
        
        // Process each element
        for(int num : nums) {
            // Traverse from right to left to avoid using updated values
            for(int j = target; j >= num; j--) {
                dp[j] = dp[j] || dp[j - num];
            }
        }
        
        // Find the largest achievable sum ≤ target
        int closestSum = 0;
        for(int j = target; j >= 0; j--) {
            if(dp[j]) {
                closestSum = j;
                break;
            }
        }
        
        return totalSum - 2 * closestSum;
    }
    
    // Approach 5: Bitset Optimization (Most Optimized)
    // Time Complexity: O(n * sum/64) - bitwise operations are very fast
    // Space Complexity: O(sum/64) - bitset uses 1 bit per boolean
    int minimumDifferenceBitset(vector<int>& nums) {
        int totalSum = 0;
        for(int num : nums) {
            totalSum += num;
        }
        
        int target = totalSum / 2;
        bitset<10001> dp;  // Assuming max sum <= 20000, so target <= 10000
        dp[0] = 1;  // Base case
        
        for(int num : nums) {
            dp |= (dp << num);  // Shift and OR operation
        }
        
        // Find the largest achievable sum ≤ target
        int closestSum = 0;
        for(int j = target; j >= 0; j--) {
            if(dp[j]) {
                closestSum = j;
                break;
            }
        }
        
        return totalSum - 2 * closestSum;
    }
    
    // Approach 6: Set-based approach (Alternative perspective)
    // Time Complexity: O(n * sum) where sum = totalSum/2
    // Space Complexity: O(sum) - using set to store possible sums
    int minimumDifferenceSet(vector<int>& nums) {
        int totalSum = 0;
        for(int num : nums) {
            totalSum += num;
        }
        
        set<int> possibleSums;
        possibleSums.insert(0);
        
        for(int num : nums) {
            set<int> newSums;
            for(int sum : possibleSums) {
                newSums.insert(sum);
                if(sum + num <= totalSum / 2) {
                    newSums.insert(sum + num);
                }
            }
            possibleSums = newSums;
        }
        
        int closestSum = *possibleSums.rbegin();  // Largest element in set
        return totalSum - 2 * closestSum;
    }
};

// Test function
void testMinimumDifference() {
    Solution sol;
    
    // Test case 1: [1,6,11,5] -> 1
    vector<int> nums1 = {1, 6, 11, 5};
    cout << "Test 1 - [1,6,11,5]:" << endl;
    cout << "Recursive: " << sol.minimumDifferenceRecursive(nums1) << endl;
    cout << "Memoization: " << sol.minimumDifferenceMemo(nums1) << endl;
    cout << "Tabulation: " << sol.minimumDifferenceTabulation(nums1) << endl;
    cout << "Space Optimized: " << sol.minimumDifferenceSpaceOptimized(nums1) << endl;
    cout << "Bitset: " << sol.minimumDifferenceBitset(nums1) << endl;
    cout << "Set-based: " << sol.minimumDifferenceSet(nums1) << endl;
    cout << "Expected: 1" << endl << endl;
    
    // Test case 2: [1,2,3,4] -> 0
    vector<int> nums2 = {1, 2, 3, 4};
    cout << "Test 2 - [1,2,3,4]:" << endl;
    cout << "Recursive: " << sol.minimumDifferenceRecursive(nums2) << endl;
    cout << "Memoization: " << sol.minimumDifferenceMemo(nums2) << endl;
    cout << "Tabulation: " << sol.minimumDifferenceTabulation(nums2) << endl;
    cout << "Space Optimized: " << sol.minimumDifferenceSpaceOptimized(nums2) << endl;
    cout << "Bitset: " << sol.minimumDifferenceBitset(nums2) << endl;
    cout << "Set-based: " << sol.minimumDifferenceSet(nums2) << endl;
    cout << "Expected: 0" << endl << endl;
    
    // Test case 3: [1,1,1,1] -> 0
    vector<int> nums3 = {1, 1, 1, 1};
    cout << "Test 3 - [1,1,1,1]:" << endl;
    cout << "Space Optimized: " << sol.minimumDifferenceSpaceOptimized(nums3) << endl;
    cout << "Expected: 0" << endl << endl;
    
    // Test case 4: [1,2,7] -> 4
    vector<int> nums4 = {1, 2, 7};
    cout << "Test 4 - [1,2,7]:" << endl;
    cout << "Space Optimized: " << sol.minimumDifferenceSpaceOptimized(nums4) << endl;
    cout << "Expected: 4" << endl << endl;
    
    // Test case 5: [1,1,1,3] -> 0
    vector<int> nums5 = {1, 1, 1, 3};
    cout << "Test 5 - [1,1,1,3]:" << endl;
    cout << "Space Optimized: " << sol.minimumDifferenceSpaceOptimized(nums5) << endl;
    cout << "Expected: 0" << endl << endl;
}

int main() {
    testMinimumDifference();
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
   - Most intuitive approach for understanding

4. Space Optimized:
   - Time: O(n * sum) - same computation
   - Space: O(sum) - only 1D array needed
   - Most practical approach for interviews

5. Bitset Optimization:
   - Time: O(n * sum/64) - bitwise operations are very fast
   - Space: O(sum/64) - bitset uses 1 bit per boolean
   - Fastest approach but limited by bitset size

6. Set-based:
   - Time: O(n * sum) - similar to DP but with set operations
   - Space: O(sum) - set to store possible sums
   - Alternative perspective, useful for understanding

MATHEMATICAL INSIGHT:
- If total sum is S, and we partition into S1 and S2 where S1 + S2 = S
- Difference = |S1 - S2| = |S1 - (S - S1)| = |2*S1 - S|
- To minimize |2*S1 - S|, we want S1 to be as close as possible to S/2
- So we find the largest possible S1 ≤ S/2

INTERVIEW INSIGHTS:
1. This problem reduces to finding the subset sum closest to totalSum/2
2. The key insight is the mathematical transformation: minimize |S1 - S2| = minimize |2*S1 - totalSum|
3. Space optimization is crucial for practical implementation
4. Bitset approach shows advanced optimization knowledge
5. Always explain the mathematical reasoning behind the approach

PATTERN RECOGNITION:
- This is a variant of the subset sum problem
- Partition problems often involve finding optimal splits
- When minimizing difference, think about getting as close as possible to half
- The "closest to target" pattern appears in many DP problems

RELATED PROBLEMS:
- Subset Sum Equal to Target (DP-14)
- Partition Equal Subset Sum (DP-15)
- Last Stone Weight II
- Target Sum (with modifications)
- 0/1 Knapsack variants

EDGE CASES TO CONSIDER:
1. All elements are equal -> difference = 0 or 1
2. Single element -> difference = element value
3. Two elements -> difference = |a - b|
4. Large sums -> consider integer overflow
*/
