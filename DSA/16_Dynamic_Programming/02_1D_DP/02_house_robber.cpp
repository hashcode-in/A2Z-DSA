#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: House Robber (DP-6)
TakeUForward: https://takeuforward.org/data-structure/dynamic-programming-house-robber-dp-6/
LeetCode: https://leetcode.com/problems/house-robber-ii/

CONCEPT:
You are a professional robber planning to rob houses along a street. Each house has a certain amount of money stashed.
All houses at this place are arranged in a circle. That means the first house is the neighbor of the last house.
Meanwhile, adjacent houses have security systems connected and it will automatically contact the police 
if two adjacent houses were broken into on the same night.

Given an integer array nums representing the amount of money of each house, 
return the maximum amount of money you can rob tonight without alerting the police.

This problem demonstrates:
1. Extension of basic House Robber with circular constraint
2. Breaking down complex constraints into simpler subproblems
3. Solving two separate linear problems and taking maximum
4. Handling edge cases with circular arrays

APPROACHES:
1. Brute Force: Try all valid combinations - O(2^n)/O(n)
2. Divide into two linear problems: O(n)/O(1)
   - Case 1: Rob houses 0 to n-2 (exclude last house)
   - Case 2: Rob houses 1 to n-1 (exclude first house)
   - Take maximum of both cases
*/

class Solution {
public:
    // Helper function for linear house robber (from previous problem)
    // Time Complexity: O(n) - Single pass through array
    // Space Complexity: O(1) - Only two variables needed
    int robLinear(vector<int>& nums, int start, int end) {
        if (start > end) return 0;
        if (start == end) return nums[start];
        
        int prev2 = nums[start];
        int prev1 = max(nums[start], nums[start + 1]);
        
        for (int i = start + 2; i <= end; i++) {
            int current = max(nums[i] + prev2, prev1);
            prev2 = prev1;
            prev1 = current;
        }
        
        return prev1;
    }
    
    // APPROACH 1: Divide into two linear subproblems
    // Time Complexity: O(n) - Two linear passes
    // Space Complexity: O(1) - Constant space
    // Reasoning: Handle circular constraint by considering two cases
    int robCircular(vector<int>& nums) {
        int n = nums.size();
        
        // Edge cases
        if (n == 0) return 0;
        if (n == 1) return nums[0];
        if (n == 2) return max(nums[0], nums[1]);
        
        // Case 1: Rob houses from 0 to n-2 (exclude last house)
        // This ensures first and last houses are not both robbed
        int case1 = robLinear(nums, 0, n - 2);
        
        // Case 2: Rob houses from 1 to n-1 (exclude first house)
        // This ensures first and last houses are not both robbed
        int case2 = robLinear(nums, 1, n - 1);
        
        // Return maximum of both cases
        return max(case1, case2);
    }
    
    // APPROACH 2: Alternative implementation with explicit arrays
    // Time Complexity: O(n) - Two linear passes
    // Space Complexity: O(n) - Two temporary arrays
    // Reasoning: More explicit but uses extra space
    int robCircularExplicit(vector<int>& nums) {
        int n = nums.size();
        
        if (n == 0) return 0;
        if (n == 1) return nums[0];
        if (n == 2) return max(nums[0], nums[1]);
        
        // Create two arrays for the two cases
        vector<int> case1(nums.begin(), nums.end() - 1);  // Exclude last house
        vector<int> case2(nums.begin() + 1, nums.end()); // Exclude first house
        
        return max(robLinearArray(case1), robLinearArray(case2));
    }
    
private:
    // Helper for array-based approach
    int robLinearArray(vector<int>& nums) {
        int n = nums.size();
        if (n == 0) return 0;
        if (n == 1) return nums[0];
        
        int prev2 = nums[0];
        int prev1 = max(nums[0], nums[1]);
        
        for (int i = 2; i < n; i++) {
            int current = max(nums[i] + prev2, prev1);
            prev2 = prev1;
            prev1 = current;
        }
        
        return prev1;
    }
    
public:
    // APPROACH 3: Single pass with state tracking
    // Time Complexity: O(n) - Single pass
    // Space Complexity: O(1) - Constant space
    // Reasoning: Track both cases simultaneously
    int robCircularSinglePass(vector<int>& nums) {
        int n = nums.size();
        
        if (n == 0) return 0;
        if (n == 1) return nums[0];
        if (n == 2) return max(nums[0], nums[1]);
        
        // Case 1: Include first house, exclude last
        int prev2_case1 = nums[0];
        int prev1_case1 = max(nums[0], nums[1]);
        
        // Case 2: Exclude first house, can include last
        int prev2_case2 = 0;
        int prev1_case2 = nums[1];
        
        for (int i = 2; i < n - 1; i++) {
            // Case 1: houses 0 to n-2
            int current_case1 = max(nums[i] + prev2_case1, prev1_case1);
            prev2_case1 = prev1_case1;
            prev1_case1 = current_case1;
            
            // Case 2: houses 1 to i
            int current_case2 = max(nums[i] + prev2_case2, prev1_case2);
            prev2_case2 = prev1_case2;
            prev1_case2 = current_case2;
        }
        
        // For case 2, consider the last house
        int final_case2 = max(nums[n-1] + prev2_case2, prev1_case2);
        
        return max(prev1_case1, final_case2);
    }
    
    // APPROACH 4: Recursive with memoization (for understanding)
    // Time Complexity: O(n) - Each subproblem solved once
    // Space Complexity: O(n) - Memoization + recursion stack
    // Reasoning: Top-down approach to understand the problem structure
    int robCircularRecursive(vector<int>& nums) {
        int n = nums.size();
        
        if (n == 0) return 0;
        if (n == 1) return nums[0];
        if (n == 2) return max(nums[0], nums[1]);
        
        // Case 1: Rob houses 0 to n-2
        vector<int> memo1(n, -1);
        int case1 = robRecursiveHelper(nums, 0, n - 2, memo1);
        
        // Case 2: Rob houses 1 to n-1
        vector<int> memo2(n, -1);
        int case2 = robRecursiveHelper(nums, 1, n - 1, memo2);
        
        return max(case1, case2);
    }
    
private:
    int robRecursiveHelper(vector<int>& nums, int start, int end, vector<int>& memo) {
        if (start > end) return 0;
        if (start == end) return nums[start];
        
        if (memo[start] != -1) return memo[start];
        
        // Include current house + rob from start+2
        int include = nums[start] + robRecursiveHelper(nums, start + 2, end, memo);
        
        // Exclude current house + rob from start+1
        int exclude = robRecursiveHelper(nums, start + 1, end, memo);
        
        memo[start] = max(include, exclude);
        return memo[start];
    }
    
public:
    // APPROACH 5: Handle special cases explicitly
    // Time Complexity: O(n) - Linear time
    // Space Complexity: O(1) - Constant space
    // Reasoning: More robust handling of edge cases
    int robCircularRobust(vector<int>& nums) {
        int n = nums.size();
        
        // Handle all edge cases explicitly
        if (n == 0) return 0;
        if (n == 1) return nums[0];
        if (n == 2) return max(nums[0], nums[1]);
        if (n == 3) return max({nums[0], nums[1], nums[2]});
        
        // For n >= 4, use the two-case approach
        return max(robLinear(nums, 0, n - 2), robLinear(nums, 1, n - 1));
    }
};

// Test function with comprehensive test cases
void runTests() {
    Solution solution;
    
    cout << "=== HOUSE ROBBER CIRCULAR PROBLEM ===" << endl;
    cout << "Testing all approaches with various test cases" << endl;
    
    // Test Case 1: Basic circular case
    vector<int> test1 = {2, 3, 2};
    cout << "\nTest 1: [2, 3, 2]" << endl;
    cout << "Expected: 3 (cannot rob both 2s as they are adjacent in circle)" << endl;
    cout << "Circular: " << solution.robCircular(test1) << endl;
    cout << "Explicit: " << solution.robCircularExplicit(test1) << endl;
    cout << "Single Pass: " << solution.robCircularSinglePass(test1) << endl;
    cout << "Recursive: " << solution.robCircularRecursive(test1) << endl;
    cout << "Robust: " << solution.robCircularRobust(test1) << endl;
    
    // Test Case 2: Another circular case
    vector<int> test2 = {1, 2, 3, 1};
    cout << "\nTest 2: [1, 2, 3, 1]" << endl;
    cout << "Expected: 4 (rob houses with values 2 and 1, but not adjacent)" << endl;
    cout << "Circular: " << solution.robCircular(test2) << endl;
    cout << "Explicit: " << solution.robCircularExplicit(test2) << endl;
    cout << "Single Pass: " << solution.robCircularSinglePass(test2) << endl;
    cout << "Recursive: " << solution.robCircularRecursive(test2) << endl;
    cout << "Robust: " << solution.robCircularRobust(test2) << endl;
    
    // Test Case 3: Larger circular case
    vector<int> test3 = {1, 2, 1, 1};
    cout << "\nTest 3: [1, 2, 1, 1]" << endl;
    cout << "Expected: 3 (rob middle houses or first and third)" << endl;
    cout << "Circular: " << solution.robCircular(test3) << endl;
    cout << "Explicit: " << solution.robCircularExplicit(test3) << endl;
    cout << "Single Pass: " << solution.robCircularSinglePass(test3) << endl;
    cout << "Recursive: " << solution.robCircularRecursive(test3) << endl;
    cout << "Robust: " << solution.robCircularRobust(test3) << endl;
    
    // Test Case 4: Single house
    vector<int> test4 = {5};
    cout << "\nTest 4: [5]" << endl;
    cout << "Expected: 5" << endl;
    cout << "Circular: " << solution.robCircular(test4) << endl;
    cout << "Robust: " << solution.robCircularRobust(test4) << endl;
    
    // Test Case 5: Two houses
    vector<int> test5 = {1, 2};
    cout << "\nTest 5: [1, 2]" << endl;
    cout << "Expected: 2" << endl;
    cout << "Circular: " << solution.robCircular(test5) << endl;
    cout << "Robust: " << solution.robCircularRobust(test5) << endl;
    
    // Test Case 6: Three houses
    vector<int> test6 = {1, 2, 3};
    cout << "\nTest 6: [1, 2, 3]" << endl;
    cout << "Expected: 3 (cannot rob 1 and 3 together as they are adjacent in circle)" << endl;
    cout << "Circular: " << solution.robCircular(test6) << endl;
    cout << "Robust: " << solution.robCircularRobust(test6) << endl;
    
    // Test Case 7: All same values
    vector<int> test7 = {5, 5, 5, 5, 5};
    cout << "\nTest 7: [5, 5, 5, 5, 5]" << endl;
    cout << "Expected: 10 (rob 2 non-adjacent houses)" << endl;
    cout << "Circular: " << solution.robCircular(test7) << endl;
    cout << "Robust: " << solution.robCircularRobust(test7) << endl;
    
    // Test Case 8: Large difference at ends
    vector<int> test8 = {100, 1, 1, 100};
    cout << "\nTest 8: [100, 1, 1, 100]" << endl;
    cout << "Expected: 100 (cannot rob both 100s as they are adjacent in circle)" << endl;
    cout << "Circular: " << solution.robCircular(test8) << endl;
    cout << "Robust: " << solution.robCircularRobust(test8) << endl;
    
    // Test Case 9: Increasing values
    vector<int> test9 = {1, 2, 3, 4, 5};
    cout << "\nTest 9: [1, 2, 3, 4, 5]" << endl;
    cout << "Expected: 8 (rob houses with values 2, 4 and something else)" << endl;
    cout << "Circular: " << solution.robCircular(test9) << endl;
    cout << "Robust: " << solution.robCircularRobust(test9) << endl;
    
    // Test Case 10: Edge case with zeros
    vector<int> test10 = {0, 0, 0, 1};
    cout << "\nTest 10: [0, 0, 0, 1]" << endl;
    cout << "Expected: 1" << endl;
    cout << "Circular: " << solution.robCircular(test10) << endl;
    cout << "Robust: " << solution.robCircularRobust(test10) << endl;
    
    // Performance comparison for larger input
    cout << "\n=== PERFORMANCE COMPARISON ===" << endl;
    vector<int> largeTest(1000);
    for (int i = 0; i < 1000; i++) {
        largeTest[i] = rand() % 100 + 1;
    }
    
    auto start = chrono::high_resolution_clock::now();
    int result1 = solution.robCircular(largeTest);
    auto end = chrono::high_resolution_clock::now();
    auto duration1 = chrono::duration_cast<chrono::microseconds>(end - start);
    
    start = chrono::high_resolution_clock::now();
    int result2 = solution.robCircularSinglePass(largeTest);
    end = chrono::high_resolution_clock::now();
    auto duration2 = chrono::duration_cast<chrono::microseconds>(end - start);
    
    start = chrono::high_resolution_clock::now();
    int result3 = solution.robCircularRobust(largeTest);
    end = chrono::high_resolution_clock::now();
    auto duration3 = chrono::duration_cast<chrono::microseconds>(end - start);
    
    cout << "Large test (1000 houses):" << endl;
    cout << "Circular result: " << result1 << " (Time: " << duration1.count() << " μs)" << endl;
    cout << "Single Pass result: " << result2 << " (Time: " << duration2.count() << " μs)" << endl;
    cout << "Robust result: " << result3 << " (Time: " << duration3.count() << " μs)" << endl;
}

int main() {
    runTests();
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:

1. PROBLEM UNDERSTANDING:
   - Identify the circular constraint: first and last houses are adjacent
   - Recognize this as an extension of the linear house robber problem
   - Understand that we cannot rob both first and last houses

2. PROBLEM DECOMPOSITION:
   - Break circular problem into two linear subproblems
   - Case 1: Rob houses 0 to n-2 (exclude last house)
   - Case 2: Rob houses 1 to n-1 (exclude first house)
   - Take maximum of both cases

3. WHY THIS APPROACH WORKS:
   - If we rob the first house, we cannot rob the last house
   - If we rob the last house, we cannot rob the first house
   - By solving both cases separately, we cover all valid possibilities
   - The optimal solution must be one of these two cases

4. EDGE CASES TO CONSIDER:
   - Single house: return that house value
   - Two houses: return maximum of the two
   - Three houses: return maximum of any single house
   - Empty array: return 0

5. OPTIMIZATION TECHNIQUES:
   - Reuse linear house robber solution
   - Space optimization: O(1) space for each linear subproblem
   - Single pass approach: solve both cases simultaneously

6. ALTERNATIVE APPROACHES:
   - Recursive with memoization (for understanding)
   - Explicit array creation (clearer but uses more space)
   - State tracking (more complex but educational)

7. COMPLEXITY ANALYSIS:
   - Time: O(n) - Two linear passes through the array
   - Space: O(1) - Only constant extra space needed
   - This is optimal for this problem

KEY TAKEAWAYS:
- House Robber Circular demonstrates problem decomposition
- Breaking complex constraints into simpler subproblems
- Reusing solutions from simpler versions of the problem
- Importance of handling edge cases in circular arrays
- Shows how to extend linear DP to circular constraints
- Multiple implementation approaches with same time complexity
- Always verify edge cases: n=1, n=2, n=3 are special
*/
