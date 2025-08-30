#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: Frog Jump (DP-3)
TakeUForward: https://takeuforward.org/data-structure/dynamic-programming-frog-jump-dp-3/

CONCEPT:
There is a frog on the 1st step of an N stairs long staircase. The frog wants to reach the Nth stair.
HEIGHT[i] is the height of the (i+1)th stair. If Frog jumps from ith to jth stair, the energy lost in the jump is given by |HEIGHT[i-1] - HEIGHT[j-1]|.
The frog can jump either one stair or two stairs at a time. Find the minimum total energy used by the frog to reach from 1st stair to Nth stair.

This is a classic DP problem that demonstrates:
1. Optimal substructure: The minimum energy to reach stair i depends on minimum energy to reach previous stairs
2. Overlapping subproblems: We compute the same subproblems multiple times in recursion
3. State transition: dp[i] = min(dp[i-1] + cost1, dp[i-2] + cost2)

APPROACHES:
1. Recursive (Brute Force): Try all possibilities - O(2^n)/O(n)
2. Memoization (Top-Down DP): Cache recursive results - O(n)/O(n)
3. Tabulation (Bottom-Up DP): Build solution iteratively - O(n)/O(n)
4. Space Optimized: Only track last two states - O(n)/O(1)
*/

class Solution {
public:
    // APPROACH 1: Recursive Solution (Brute Force)
    // Time Complexity: O(2^n) - Each step has 2 choices (1 step or 2 steps)
    // Space Complexity: O(n) - Recursion stack depth
    // Reasoning: Explores all possible paths, leading to exponential time
    int frogJumpRecursive(vector<int>& heights) {
        int n = heights.size();
        return frogJumpHelper(heights, n - 1);
    }
    
private:
    int frogJumpHelper(vector<int>& heights, int index) {
        // Base case: if we're at the first stair, no energy needed
        if (index == 0) {
            return 0;
        }
        
        // Jump from previous stair (index-1 to index)
        int oneStep = frogJumpHelper(heights, index - 1) + abs(heights[index] - heights[index - 1]);
        
        int twoStep = INT_MAX;
        // Jump from two stairs back (index-2 to index) if possible
        if (index > 1) {
            twoStep = frogJumpHelper(heights, index - 2) + abs(heights[index] - heights[index - 2]);
        }
        
        return min(oneStep, twoStep);
    }
    
public:
    // APPROACH 2: Memoization (Top-Down DP)
    // Time Complexity: O(n) - Each subproblem solved once
    // Space Complexity: O(n) - Memoization array + recursion stack
    // Reasoning: Caches results to avoid recomputing same subproblems
    int frogJumpMemoization(vector<int>& heights) {
        int n = heights.size();
        vector<int> memo(n, -1);
        return frogJumpMemoHelper(heights, n - 1, memo);
    }
    
private:
    int frogJumpMemoHelper(vector<int>& heights, int index, vector<int>& memo) {
        // Base case
        if (index == 0) {
            return 0;
        }
        
        // If already computed, return cached result
        if (memo[index] != -1) {
            return memo[index];
        }
        
        // Compute and cache the result
        int oneStep = frogJumpMemoHelper(heights, index - 1, memo) + abs(heights[index] - heights[index - 1]);
        
        int twoStep = INT_MAX;
        if (index > 1) {
            twoStep = frogJumpMemoHelper(heights, index - 2, memo) + abs(heights[index] - heights[index - 2]);
        }
        
        memo[index] = min(oneStep, twoStep);
        return memo[index];
    }
    
public:
    // APPROACH 3: Tabulation (Bottom-Up DP)
    // Time Complexity: O(n) - Single pass through array
    // Space Complexity: O(n) - DP array
    // Reasoning: Build solution from base cases up to final answer
    int frogJumpTabulation(vector<int>& heights) {
        int n = heights.size();
        if (n == 1) return 0;
        
        // dp[i] represents minimum energy to reach stair i
        vector<int> dp(n);
        
        // Base cases
        dp[0] = 0;  // No energy needed to stay at first stair
        dp[1] = abs(heights[1] - heights[0]);  // Energy to reach second stair
        
        // Fill the DP array
        for (int i = 2; i < n; i++) {
            // Option 1: Jump from previous stair
            int oneStep = dp[i - 1] + abs(heights[i] - heights[i - 1]);
            
            // Option 2: Jump from two stairs back
            int twoStep = dp[i - 2] + abs(heights[i] - heights[i - 2]);
            
            dp[i] = min(oneStep, twoStep);
        }
        
        return dp[n - 1];
    }
    
    // APPROACH 4: Space Optimized DP
    // Time Complexity: O(n) - Single pass through array
    // Space Complexity: O(1) - Only two variables needed
    // Reasoning: Only need previous two states, not entire DP array
    int frogJumpOptimized(vector<int>& heights) {
        int n = heights.size();
        if (n == 1) return 0;
        
        // Only track two previous states
        int prev2 = 0;  // dp[i-2]
        int prev1 = abs(heights[1] - heights[0]);  // dp[i-1]
        
        for (int i = 2; i < n; i++) {
            int oneStep = prev1 + abs(heights[i] - heights[i - 1]);
            int twoStep = prev2 + abs(heights[i] - heights[i - 2]);
            
            int current = min(oneStep, twoStep);
            prev2 = prev1;
            prev1 = current;
        }
        
        return prev1;
    }
    
    // APPROACH 5: Alternative DP with explicit state tracking
    // Time Complexity: O(n) - Single pass
    // Space Complexity: O(1) - Two variables
    // Reasoning: Track minimum energy at each step explicitly
    int frogJumpAlternative(vector<int>& heights) {
        int n = heights.size();
        if (n == 1) return 0;
        
        int first = 0;  // Minimum energy to reach stair 0
        int second = abs(heights[1] - heights[0]);  // Minimum energy to reach stair 1
        
        for (int i = 2; i < n; i++) {
            int current = min(
                second + abs(heights[i] - heights[i - 1]),  // From previous stair
                first + abs(heights[i] - heights[i - 2])    // From two stairs back
            );
            first = second;
            second = current;
        }
        
        return second;
    }
};

// Test function with comprehensive test cases
void runTests() {
    Solution solution;
    
    cout << "=== FROG JUMP PROBLEM ===" << endl;
    cout << "Testing all approaches with various test cases" << endl;
    
    // Test Case 1: Basic case from TakeUForward
    vector<int> test1 = {10, 20, 30, 10};
    cout << "\nTest 1: [10, 20, 30, 10]" << endl;
    cout << "Expected: 20 (0->1->3: |10-20| + |20-10| = 10 + 10 = 20)" << endl;
    cout << "Recursive: " << solution.frogJumpRecursive(test1) << endl;
    cout << "Memoization: " << solution.frogJumpMemoization(test1) << endl;
    cout << "Tabulation: " << solution.frogJumpTabulation(test1) << endl;
    cout << "Optimized: " << solution.frogJumpOptimized(test1) << endl;
    cout << "Alternative: " << solution.frogJumpAlternative(test1) << endl;
    
    // Test Case 2: Another example
    vector<int> test2 = {7, 4, 4, 2, 6, 6, 3, 4};
    cout << "\nTest 2: [7, 4, 4, 2, 6, 6, 3, 4]" << endl;
    cout << "Expected: 7" << endl;
    cout << "Recursive: " << solution.frogJumpRecursive(test2) << endl;
    cout << "Memoization: " << solution.frogJumpMemoization(test2) << endl;
    cout << "Tabulation: " << solution.frogJumpTabulation(test2) << endl;
    cout << "Optimized: " << solution.frogJumpOptimized(test2) << endl;
    cout << "Alternative: " << solution.frogJumpAlternative(test2) << endl;
    
    // Test Case 3: Single stair
    vector<int> test3 = {10};
    cout << "\nTest 3: [10]" << endl;
    cout << "Expected: 0" << endl;
    cout << "Tabulation: " << solution.frogJumpTabulation(test3) << endl;
    cout << "Optimized: " << solution.frogJumpOptimized(test3) << endl;
    
    // Test Case 4: Two stairs
    vector<int> test4 = {10, 50};
    cout << "\nTest 4: [10, 50]" << endl;
    cout << "Expected: 40" << endl;
    cout << "Tabulation: " << solution.frogJumpTabulation(test4) << endl;
    cout << "Optimized: " << solution.frogJumpOptimized(test4) << endl;
    
    // Test Case 5: Increasing heights
    vector<int> test5 = {1, 2, 3, 4, 5};
    cout << "\nTest 5: [1, 2, 3, 4, 5]" << endl;
    cout << "Expected: 3 (0->2->4: |1-3| + |3-5| = 2 + 2 = 4 vs 0->1->3->4: 1+1+1=3)" << endl;
    cout << "Optimized: " << solution.frogJumpOptimized(test5) << endl;
    
    // Test Case 6: Decreasing heights
    vector<int> test6 = {5, 4, 3, 2, 1};
    cout << "\nTest 6: [5, 4, 3, 2, 1]" << endl;
    cout << "Expected: 2 (0->2->4: |5-3| + |3-1| = 2 + 2 = 4 vs 0->1->3->4: 1+1+1=3 vs 0->1->2->4: 1+1+1=3)" << endl;
    cout << "Optimized: " << solution.frogJumpOptimized(test6) << endl;
    
    // Test Case 7: Large difference
    vector<int> test7 = {1, 100, 1, 1, 1};
    cout << "\nTest 7: [1, 100, 1, 1, 1]" << endl;
    cout << "Expected: 2 (0->2->4: |1-1| + |1-1| = 0 + 0 = 0, but need to add cost to reach 2)" << endl;
    cout << "Optimized: " << solution.frogJumpOptimized(test7) << endl;
    
    // Performance comparison for larger input
    cout << "\n=== PERFORMANCE COMPARISON ===" << endl;
    vector<int> largeTest(1000);
    for (int i = 0; i < 1000; i++) {
        largeTest[i] = rand() % 100 + 1;
    }
    
    auto start = chrono::high_resolution_clock::now();
    int result1 = solution.frogJumpMemoization(largeTest);
    auto end = chrono::high_resolution_clock::now();
    auto duration1 = chrono::duration_cast<chrono::microseconds>(end - start);
    
    start = chrono::high_resolution_clock::now();
    int result2 = solution.frogJumpOptimized(largeTest);
    end = chrono::high_resolution_clock::now();
    auto duration2 = chrono::duration_cast<chrono::microseconds>(end - start);
    
    cout << "Large test (1000 stairs):" << endl;
    cout << "Memoization result: " << result1 << " (Time: " << duration1.count() << " μs)" << endl;
    cout << "Optimized result: " << result2 << " (Time: " << duration2.count() << " μs)" << endl;
}

int main() {
    runTests();
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:

1. PROBLEM UNDERSTANDING:
   - Identify the constraint: frog can jump 1 or 2 steps
   - Recognize this as an optimization problem with energy cost
   - Understand that we need to find minimum total energy

2. DP PATTERN RECOGNITION:
   - This is a classic 1D DP problem similar to climbing stairs
   - State: dp[i] = minimum energy to reach stair i
   - Transition: dp[i] = min(dp[i-1] + cost1, dp[i-2] + cost2)
   - Base cases: dp[0] = 0, dp[1] = |heights[1] - heights[0]|

3. APPROACH EVOLUTION:
   - Start with recursive solution to understand the problem
   - Add memoization to optimize overlapping subproblems
   - Convert to tabulation for better space usage
   - Optimize space to O(1) by tracking only necessary states

4. SPACE OPTIMIZATION TECHNIQUE:
   - Identify that we only need previous two states
   - Replace DP array with two variables
   - This is a common optimization pattern in 1D DP

5. COST CALCULATION:
   - Energy cost is absolute difference in heights
   - Need to consider both 1-step and 2-step jumps
   - Choose the minimum cost option at each step

6. EDGE CASES TO CONSIDER:
   - Single stair (no movement needed)
   - Two stairs (only one option)
   - Large height differences
   - Monotonic sequences (increasing/decreasing)

KEY TAKEAWAYS:
- Frog Jump demonstrates classic DP state transition
- Shows evolution from recursion to optimized DP
- Space optimization is crucial for interview discussions
- Cost calculation involves absolute differences
- Always consider edge cases and test thoroughly
- This pattern appears in many similar problems (climbing stairs, house robber, etc.)
*/
