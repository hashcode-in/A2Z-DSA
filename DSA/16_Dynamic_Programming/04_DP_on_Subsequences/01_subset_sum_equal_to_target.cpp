#include <bits/stdc++.h>
using namespace std;

/*
Problem: Subset sum equal to target (DP-14)
Link: https://leetcode.com/problems/partition-equal-subset-sum/ (related)

Problem Statement:
Given an array of non-negative integers and a target sum, determine if there is a subset 
of the given set with sum equal to given target.

Example:
Input: arr = [3, 34, 4, 12, 5, 2], target = 9
Output: true
Explanation: There is a subset (4, 5) with sum 9.

Key Insights:
1. This is a classic 0/1 knapsack variant problem
2. For each element, we have two choices: include it or exclude it
3. We need to check if any subset sums to the target
4. Can be solved using recursion with memoization or tabulation
5. Space can be optimized from O(n*target) to O(target)

Approaches:
1. Recursive (Exponential time)
2. Memoization (Top-down DP)
3. Tabulation (Bottom-up DP)
4. Space Optimized Tabulation
5. Bitset optimization (for small targets)

Time Complexity: O(n * target)
Space Complexity: O(n * target) for 2D DP, O(target) for space optimized
*/

// Approach 1: Recursive Solution (TLE - for understanding)
// Time: O(2^n), Space: O(n) - recursion stack
bool solveRecursive(vector<int>& arr, int index, int target) {
    // Base cases
    if (target == 0) return true;  // Found a subset with sum = target
    if (index == 0) return arr[0] == target;  // Only first element left
    
    // Choice 1: Don't take current element
    bool notTake = solveRecursive(arr, index - 1, target);
    
    // Choice 2: Take current element (if possible)
    bool take = false;
    if (arr[index] <= target) {
        take = solveRecursive(arr, index - 1, target - arr[index]);
    }
    
    return take || notTake;
}

// Approach 2: Memoization (Top-down DP)
// Time: O(n * target), Space: O(n * target) + O(n) recursion stack
bool solveMemo(vector<int>& arr, int index, int target, vector<vector<int>>& dp) {
    // Base cases
    if (target == 0) return true;
    if (index == 0) return arr[0] == target;
    
    // Check if already computed
    if (dp[index][target] != -1) {
        return dp[index][target];
    }
    
    // Choice 1: Don't take current element
    bool notTake = solveMemo(arr, index - 1, target, dp);
    
    // Choice 2: Take current element (if possible)
    bool take = false;
    if (arr[index] <= target) {
        take = solveMemo(arr, index - 1, target - arr[index], dp);
    }
    
    return dp[index][target] = (take || notTake);
}

// Approach 3: Tabulation (Bottom-up DP)
// Time: O(n * target), Space: O(n * target)
bool solveTabulation(vector<int>& arr, int target) {
    int n = arr.size();
    vector<vector<bool>> dp(n, vector<bool>(target + 1, false));
    
    // Base case: target = 0 is always achievable (empty subset)
    for (int i = 0; i < n; i++) {
        dp[i][0] = true;
    }
    
    // Base case: only first element
    if (arr[0] <= target) {
        dp[0][arr[0]] = true;
    }
    
    // Fill the dp table
    for (int i = 1; i < n; i++) {
        for (int t = 1; t <= target; t++) {
            // Choice 1: Don't take current element
            bool notTake = dp[i-1][t];
            
            // Choice 2: Take current element (if possible)
            bool take = false;
            if (arr[i] <= t) {
                take = dp[i-1][t - arr[i]];
            }
            
            dp[i][t] = take || notTake;
        }
    }
    
    return dp[n-1][target];
}

// Approach 4: Space Optimized Tabulation
// Time: O(n * target), Space: O(target)
bool solveSpaceOptimized(vector<int>& arr, int target) {
    int n = arr.size();
    vector<bool> prev(target + 1, false), curr(target + 1, false);
    
    // Base case: target = 0 is always achievable
    prev[0] = curr[0] = true;
    
    // Base case: only first element
    if (arr[0] <= target) {
        prev[arr[0]] = true;
    }
    
    // Fill the dp arrays
    for (int i = 1; i < n; i++) {
        for (int t = 1; t <= target; t++) {
            // Choice 1: Don't take current element
            bool notTake = prev[t];
            
            // Choice 2: Take current element (if possible)
            bool take = false;
            if (arr[i] <= t) {
                take = prev[t - arr[i]];
            }
            
            curr[t] = take || notTake;
        }
        prev = curr;
    }
    
    return prev[target];
}

// Approach 5: Further Space Optimized (Single Array)
// Time: O(n * target), Space: O(target)
bool solveSingleArray(vector<int>& arr, int target) {
    int n = arr.size();
    vector<bool> dp(target + 1, false);
    
    // Base case: target = 0 is always achievable
    dp[0] = true;
    
    // Process each element
    for (int i = 0; i < n; i++) {
        // Traverse from right to left to avoid using updated values
        for (int t = target; t >= arr[i]; t--) {
            dp[t] = dp[t] || dp[t - arr[i]];
        }
    }
    
    return dp[target];
}

// Approach 6: Bitset Optimization (for small targets)
// Time: O(n * target/32), Space: O(target/32)
bool solveBitset(vector<int>& arr, int target) {
    bitset<10001> dp; // Assuming target <= 10000
    dp[0] = 1; // Base case: sum 0 is always possible
    
    for (int num : arr) {
        dp |= (dp << num); // Shift and OR to get all possible sums
    }
    
    return dp[target];
}

// Helper function to print subset (for demonstration)
void printSubset(vector<int>& arr, int target) {
    int n = arr.size();
    vector<vector<bool>> dp(n, vector<bool>(target + 1, false));
    
    // Fill dp table (same as tabulation)
    for (int i = 0; i < n; i++) {
        dp[i][0] = true;
    }
    
    if (arr[0] <= target) {
        dp[0][arr[0]] = true;
    }
    
    for (int i = 1; i < n; i++) {
        for (int t = 1; t <= target; t++) {
            bool notTake = dp[i-1][t];
            bool take = false;
            if (arr[i] <= t) {
                take = dp[i-1][t - arr[i]];
            }
            dp[i][t] = take || notTake;
        }
    }
    
    if (!dp[n-1][target]) {
        cout << "No subset found with sum " << target << "\n";
        return;
    }
    
    // Backtrack to find the subset
    vector<int> subset;
    int i = n - 1, t = target;
    
    while (i > 0 && t > 0) {
        // If current element is included
        if (dp[i-1][t - arr[i]] && arr[i] <= t) {
            subset.push_back(arr[i]);
            t -= arr[i];
        }
        i--;
    }
    
    // Check first element
    if (t != 0 && arr[0] == t) {
        subset.push_back(arr[0]);
    }
    
    cout << "Subset with sum " << target << ": ";
    for (int x : subset) {
        cout << x << " ";
    }
    cout << "\n";
}

// Main function
bool subsetSumToK(vector<int>& arr, int k) {
    return solveSingleArray(arr, k);
}

// Test function
void testSubsetSum() {
    cout << "\n=== Testing Subset Sum Equal to Target (DP-14) ===\n";
    
    // Test case 1: Basic case
    vector<int> arr1 = {3, 34, 4, 12, 5, 2};
    int target1 = 9;
    cout << "Test 1 - Array: [3,34,4,12,5,2], Target: 9\n";
    cout << "Expected: true, Got: " << (subsetSumToK(arr1, target1) ? "true" : "false") << "\n";
    printSubset(arr1, target1);
    
    // Test case 2: No subset possible
    vector<int> arr2 = {3, 34, 4, 12, 5, 2};
    int target2 = 30;
    cout << "\nTest 2 - Array: [3,34,4,12,5,2], Target: 30\n";
    cout << "Expected: false, Got: " << (subsetSumToK(arr2, target2) ? "true" : "false") << "\n";
    printSubset(arr2, target2);
    
    // Test case 3: Single element
    vector<int> arr3 = {7};
    int target3 = 7;
    cout << "\nTest 3 - Array: [7], Target: 7\n";
    cout << "Expected: true, Got: " << (subsetSumToK(arr3, target3) ? "true" : "false") << "\n";
    
    // Test case 4: Target = 0
    vector<int> arr4 = {1, 2, 3};
    int target4 = 0;
    cout << "\nTest 4 - Array: [1,2,3], Target: 0\n";
    cout << "Expected: true, Got: " << (subsetSumToK(arr4, target4) ? "true" : "false") << "\n";
    
    // Test case 5: All elements needed
    vector<int> arr5 = {1, 2, 3, 4};
    int target5 = 10;
    cout << "\nTest 5 - Array: [1,2,3,4], Target: 10\n";
    cout << "Expected: true, Got: " << (subsetSumToK(arr5, target5) ? "true" : "false") << "\n";
    printSubset(arr5, target5);
    
    // Test all approaches for verification
    vector<int> test = {3, 34, 4, 12, 5, 2};
    int testTarget = 9;
    cout << "\n=== Comparing All Approaches ===\n";
    
    // Approach 1: Recursive
    cout << "Recursive: " << (solveRecursive(test, test.size() - 1, testTarget) ? "true" : "false") << "\n";
    
    // Approach 2: Memoization
    vector<vector<int>> dp(test.size(), vector<int>(testTarget + 1, -1));
    cout << "Memoization: " << (solveMemo(test, test.size() - 1, testTarget, dp) ? "true" : "false") << "\n";
    
    // Approach 3: Tabulation
    cout << "Tabulation: " << (solveTabulation(test, testTarget) ? "true" : "false") << "\n";
    
    // Approach 4: Space Optimized
    cout << "Space Optimized: " << (solveSpaceOptimized(test, testTarget) ? "true" : "false") << "\n";
    
    // Approach 5: Single Array
    cout << "Single Array: " << (solveSingleArray(test, testTarget) ? "true" : "false") << "\n";
    
    // Approach 6: Bitset
    cout << "Bitset: " << (solveBitset(test, testTarget) ? "true" : "false") << "\n";
}

int main() {
    testSubsetSum();
    return 0;
}

/*
Complexity Analysis:

1. Recursive Approach:
   - Time: O(2^n) - exponential due to two choices for each element
   - Space: O(n) - recursion stack depth
   - Not practical for large inputs

2. Memoization:
   - Time: O(n * target) - each state computed once
   - Space: O(n * target) + O(n) - dp table + recursion stack
   - Good for understanding the problem structure

3. Tabulation:
   - Time: O(n * target) - fill entire 2D dp table
   - Space: O(n * target) - 2D dp table
   - Bottom-up approach, no recursion overhead

4. Space Optimized:
   - Time: O(n * target) - same computation
   - Space: O(target) - only need previous row
   - Optimal space complexity for standard DP

5. Single Array:
   - Time: O(n * target) - same computation
   - Space: O(target) - single array with reverse traversal
   - Most space efficient standard approach

6. Bitset Optimization:
   - Time: O(n * target/32) - bitwise operations are faster
   - Space: O(target/32) - bitset compression
   - Fastest for small targets, limited by bitset size

Key Insights for Interviews:

1. **Problem Recognition**: This is a classic 0/1 knapsack variant
   - Each element can be either included or excluded
   - Goal is to achieve exact target sum

2. **State Definition**: dp[i][target] = can we achieve target using first i elements
   - Base cases: target = 0 (always true), single element cases

3. **Transition**: dp[i][target] = dp[i-1][target] || dp[i-1][target-arr[i]]
   - Either don't take current element OR take it (if possible)

4. **Space Optimization**: Can reduce from O(n*target) to O(target)
   - Only need previous row to compute current row
   - Reverse traversal prevents overwriting needed values

5. **Bitset Trick**: For small targets, bitset can provide significant speedup
   - Each bit represents whether a sum is achievable
   - Left shift by arr[i] and OR gives all new possible sums

Pattern Recognition:
- This is the foundation for many DP problems
- Partition problems, knapsack variants, subset problems
- Key insight: binary choice for each element

Interview Discussion Points:
1. Why we need DP instead of greedy approach
2. How to optimize space complexity
3. Handling edge cases (empty array, target = 0)
4. Extension to count number of subsets
5. Extension to find the actual subset
6. Bitset optimization for competitive programming

Common Variations:
1. Count number of subsets with given sum
2. Partition array into two equal sum subsets
3. Minimum subset sum difference
4. Target sum with +/- signs
5. Coin change problems

This problem is fundamental to understanding subsequence DP and serves as
a building block for many advanced DP problems in competitive programming.
*/
