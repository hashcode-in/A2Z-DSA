#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: Frog Jump with k distances (DP-4)
TakeUForward: https://takeuforward.org/data-structure/dynamic-programming-frog-jump-with-k-distances-dp-4/

CONCEPT:
This is an extension of the basic frog jump problem. There is a frog on the 1st step of an N stairs long staircase. 
The frog wants to reach the Nth stair. HEIGHT[i] is the height of the (i+1)th stair. 
If Frog jumps from ith to jth stair, the energy lost in the jump is given by |HEIGHT[i-1] - HEIGHT[j-1]|.
The frog can jump at most K stairs at a time. Find the minimum total energy used by the frog to reach from 1st stair to Nth stair.

This problem demonstrates:
1. Generalization of the basic frog jump problem
2. How to handle variable number of choices in DP
3. State transition with multiple options: dp[i] = min(dp[i-j] + cost) for all valid j from 1 to k
4. Loop-based state transitions in DP

APPROACHES:
1. Recursive (Brute Force): Try all k possibilities - O(k^n)/O(n)
2. Memoization (Top-Down DP): Cache recursive results - O(n*k)/O(n)
3. Tabulation (Bottom-Up DP): Build solution iteratively - O(n*k)/O(n)
4. Space Optimized: Only track last k states - O(n*k)/O(k)
*/

class Solution {
public:
    // APPROACH 1: Recursive Solution (Brute Force)
    // Time Complexity: O(k^n) - Each step has k choices
    // Space Complexity: O(n) - Recursion stack depth
    // Reasoning: Explores all possible paths with k choices at each step
    int frogJumpKRecursive(vector<int>& heights, int k) {
        int n = heights.size();
        return frogJumpKHelper(heights, n - 1, k);
    }
    
private:
    int frogJumpKHelper(vector<int>& heights, int index, int k) {
        // Base case: if we're at the first stair, no energy needed
        if (index == 0) {
            return 0;
        }
        
        int minEnergy = INT_MAX;
        
        // Try all possible jumps from 1 to k steps
        for (int jump = 1; jump <= k && index - jump >= 0; jump++) {
            int energy = frogJumpKHelper(heights, index - jump, k) + 
                        abs(heights[index] - heights[index - jump]);
            minEnergy = min(minEnergy, energy);
        }
        
        return minEnergy;
    }
    
public:
    // APPROACH 2: Memoization (Top-Down DP)
    // Time Complexity: O(n*k) - Each subproblem solved once, k choices per subproblem
    // Space Complexity: O(n) - Memoization array + recursion stack
    // Reasoning: Caches results to avoid recomputing same subproblems
    int frogJumpKMemoization(vector<int>& heights, int k) {
        int n = heights.size();
        vector<int> memo(n, -1);
        return frogJumpKMemoHelper(heights, n - 1, k, memo);
    }
    
private:
    int frogJumpKMemoHelper(vector<int>& heights, int index, int k, vector<int>& memo) {
        // Base case
        if (index == 0) {
            return 0;
        }
        
        // If already computed, return cached result
        if (memo[index] != -1) {
            return memo[index];
        }
        
        int minEnergy = INT_MAX;
        
        // Try all possible jumps from 1 to k steps
        for (int jump = 1; jump <= k && index - jump >= 0; jump++) {
            int energy = frogJumpKMemoHelper(heights, index - jump, k, memo) + 
                        abs(heights[index] - heights[index - jump]);
            minEnergy = min(minEnergy, energy);
        }
        
        memo[index] = minEnergy;
        return memo[index];
    }
    
public:
    // APPROACH 3: Tabulation (Bottom-Up DP)
    // Time Complexity: O(n*k) - For each position, check k previous positions
    // Space Complexity: O(n) - DP array
    // Reasoning: Build solution from base cases up to final answer
    int frogJumpKTabulation(vector<int>& heights, int k) {
        int n = heights.size();
        if (n == 1) return 0;
        
        // dp[i] represents minimum energy to reach stair i
        vector<int> dp(n, INT_MAX);
        
        // Base case
        dp[0] = 0;  // No energy needed to stay at first stair
        
        // Fill the DP array
        for (int i = 1; i < n; i++) {
            // Try all possible jumps from previous k positions
            for (int jump = 1; jump <= k && i - jump >= 0; jump++) {
                if (dp[i - jump] != INT_MAX) {
                    int energy = dp[i - jump] + abs(heights[i] - heights[i - jump]);
                    dp[i] = min(dp[i], energy);
                }
            }
        }
        
        return dp[n - 1];
    }
    
    // APPROACH 4: Space Optimized DP
    // Time Complexity: O(n*k) - For each position, check k previous positions
    // Space Complexity: O(k) - Only track last k states
    // Reasoning: Only need previous k states, not entire DP array
    int frogJumpKOptimized(vector<int>& heights, int k) {
        int n = heights.size();
        if (n == 1) return 0;
        
        // Only track last k states using a deque
        deque<int> dp;
        dp.push_back(0);  // dp[0] = 0
        
        for (int i = 1; i < n; i++) {
            int minEnergy = INT_MAX;
            
            // Check all positions within k jumps
            for (int j = 0; j < dp.size() && j < k; j++) {
                int prevIndex = i - j - 1;
                if (prevIndex >= 0) {
                    int energy = dp[j] + abs(heights[i] - heights[prevIndex]);
                    minEnergy = min(minEnergy, energy);
                }
            }
            
            dp.push_front(minEnergy);
            
            // Keep only k elements
            if (dp.size() > k) {
                dp.pop_back();
            }
        }
        
        return dp[0];
    }
    
    // APPROACH 5: Alternative Space Optimized using vector
    // Time Complexity: O(n*k) - For each position, check k previous positions
    // Space Complexity: O(k) - Only track last k states
    // Reasoning: Use circular buffer approach with vector
    int frogJumpKOptimizedVector(vector<int>& heights, int k) {
        int n = heights.size();
        if (n == 1) return 0;
        
        // Use vector to store last k values
        vector<int> dp(min(n, k + 1), INT_MAX);
        dp[0] = 0;
        
        for (int i = 1; i < n; i++) {
            int minEnergy = INT_MAX;
            
            // Try all possible jumps from 1 to k steps
            for (int jump = 1; jump <= k && i - jump >= 0; jump++) {
                int prevPos = (i - jump) % (k + 1);
                if (dp[prevPos] != INT_MAX) {
                    int energy = dp[prevPos] + abs(heights[i] - heights[i - jump]);
                    minEnergy = min(minEnergy, energy);
                }
            }
            
            dp[i % (k + 1)] = minEnergy;
        }
        
        return dp[(n - 1) % (k + 1)];
    }
    
    // APPROACH 6: Simple Space Optimized (most intuitive)
    // Time Complexity: O(n*k) - For each position, check k previous positions
    // Space Complexity: O(k) - Only track last k states
    // Reasoning: Keep sliding window of size k
    int frogJumpKSimpleOptimized(vector<int>& heights, int k) {
        int n = heights.size();
        if (n == 1) return 0;
        
        // Keep track of minimum energy for last k positions
        vector<int> prev(k, INT_MAX);
        prev[0] = 0;  // Energy to reach position 0
        
        for (int i = 1; i < n; i++) {
            int minEnergy = INT_MAX;
            
            // Check all previous k positions
            for (int j = 0; j < k && i - j - 1 >= 0; j++) {
                if (prev[j] != INT_MAX) {
                    int energy = prev[j] + abs(heights[i] - heights[i - j - 1]);
                    minEnergy = min(minEnergy, energy);
                }
            }
            
            // Shift the array and add new value
            for (int j = k - 1; j > 0; j--) {
                prev[j] = prev[j - 1];
            }
            prev[0] = minEnergy;
        }
        
        return prev[0];
    }
};

// Test function with comprehensive test cases
void runTests() {
    Solution solution;
    
    cout << "=== FROG JUMP WITH K DISTANCES PROBLEM ===" << endl;
    cout << "Testing all approaches with various test cases" << endl;
    
    // Test Case 1: Basic case with k=2 (same as original frog jump)
    vector<int> test1 = {10, 20, 30, 10};
    int k1 = 2;
    cout << "\nTest 1: [10, 20, 30, 10], k=2" << endl;
    cout << "Expected: 20 (same as basic frog jump)" << endl;
    cout << "Recursive: " << solution.frogJumpKRecursive(test1, k1) << endl;
    cout << "Memoization: " << solution.frogJumpKMemoization(test1, k1) << endl;
    cout << "Tabulation: " << solution.frogJumpKTabulation(test1, k1) << endl;
    cout << "Optimized: " << solution.frogJumpKOptimized(test1, k1) << endl;
    cout << "Simple Optimized: " << solution.frogJumpKSimpleOptimized(test1, k1) << endl;
    
    // Test Case 2: With k=3, more options
    vector<int> test2 = {10, 20, 30, 10};
    int k2 = 3;
    cout << "\nTest 2: [10, 20, 30, 10], k=3" << endl;
    cout << "Expected: 10 (0->3 directly: |10-10| = 0, but need to consider reachability)" << endl;
    cout << "Recursive: " << solution.frogJumpKRecursive(test2, k2) << endl;
    cout << "Memoization: " << solution.frogJumpKMemoization(test2, k2) << endl;
    cout << "Tabulation: " << solution.frogJumpKTabulation(test2, k2) << endl;
    cout << "Optimized: " << solution.frogJumpKOptimized(test2, k2) << endl;
    cout << "Simple Optimized: " << solution.frogJumpKSimpleOptimized(test2, k2) << endl;
    
    // Test Case 3: Larger example
    vector<int> test3 = {7, 4, 4, 2, 6, 6, 3, 4};
    int k3 = 3;
    cout << "\nTest 3: [7, 4, 4, 2, 6, 6, 3, 4], k=3" << endl;
    cout << "Expected: Better than k=2 case due to more options" << endl;
    cout << "Recursive: " << solution.frogJumpKRecursive(test3, k3) << endl;
    cout << "Memoization: " << solution.frogJumpKMemoization(test3, k3) << endl;
    cout << "Tabulation: " << solution.frogJumpKTabulation(test3, k3) << endl;
    cout << "Optimized: " << solution.frogJumpKOptimized(test3, k3) << endl;
    cout << "Simple Optimized: " << solution.frogJumpKSimpleOptimized(test3, k3) << endl;
    
    // Test Case 4: k=1 (only one step at a time)
    vector<int> test4 = {1, 2, 3, 4, 5};
    int k4 = 1;
    cout << "\nTest 4: [1, 2, 3, 4, 5], k=1" << endl;
    cout << "Expected: 4 (must go step by step: 1+1+1+1=4)" << endl;
    cout << "Tabulation: " << solution.frogJumpKTabulation(test4, k4) << endl;
    cout << "Simple Optimized: " << solution.frogJumpKSimpleOptimized(test4, k4) << endl;
    
    // Test Case 5: Large k (can jump to any position)
    vector<int> test5 = {1, 100, 1, 1, 1};
    int k5 = 4;
    cout << "\nTest 5: [1, 100, 1, 1, 1], k=4" << endl;
    cout << "Expected: 0 (can jump directly from 0 to 4: |1-1| = 0)" << endl;
    cout << "Tabulation: " << solution.frogJumpKTabulation(test5, k5) << endl;
    cout << "Simple Optimized: " << solution.frogJumpKSimpleOptimized(test5, k5) << endl;
    
    // Test Case 6: Single stair
    vector<int> test6 = {10};
    int k6 = 3;
    cout << "\nTest 6: [10], k=3" << endl;
    cout << "Expected: 0" << endl;
    cout << "Tabulation: " << solution.frogJumpKTabulation(test6, k6) << endl;
    cout << "Simple Optimized: " << solution.frogJumpKSimpleOptimized(test6, k6) << endl;
    
    // Performance comparison for larger input
    cout << "\n=== PERFORMANCE COMPARISON ===" << endl;
    vector<int> largeTest(100);
    for (int i = 0; i < 100; i++) {
        largeTest[i] = rand() % 50 + 1;
    }
    int kLarge = 5;
    
    auto start = chrono::high_resolution_clock::now();
    int result1 = solution.frogJumpKMemoization(largeTest, kLarge);
    auto end = chrono::high_resolution_clock::now();
    auto duration1 = chrono::duration_cast<chrono::microseconds>(end - start);
    
    start = chrono::high_resolution_clock::now();
    int result2 = solution.frogJumpKTabulation(largeTest, kLarge);
    end = chrono::high_resolution_clock::now();
    auto duration2 = chrono::duration_cast<chrono::microseconds>(end - start);
    
    start = chrono::high_resolution_clock::now();
    int result3 = solution.frogJumpKSimpleOptimized(largeTest, kLarge);
    end = chrono::high_resolution_clock::now();
    auto duration3 = chrono::duration_cast<chrono::microseconds>(end - start);
    
    cout << "Large test (100 stairs, k=5):" << endl;
    cout << "Memoization result: " << result1 << " (Time: " << duration1.count() << " μs)" << endl;
    cout << "Tabulation result: " << result2 << " (Time: " << duration2.count() << " μs)" << endl;
    cout << "Simple Optimized result: " << result3 << " (Time: " << duration3.count() << " μs)" << endl;
}

int main() {
    runTests();
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:

1. PROBLEM UNDERSTANDING:
   - Generalization of basic frog jump problem
   - Frog can now jump 1 to k steps instead of just 1 or 2
   - Need to find minimum energy among all possible jump combinations

2. DP PATTERN RECOGNITION:
   - This is still a 1D DP problem but with k choices at each step
   - State: dp[i] = minimum energy to reach stair i
   - Transition: dp[i] = min(dp[i-j] + cost) for all valid j from 1 to k
   - Base case: dp[0] = 0

3. APPROACH EVOLUTION:
   - Start with recursive solution with k choices
   - Add memoization to optimize overlapping subproblems
   - Convert to tabulation with nested loop for k choices
   - Optimize space to O(k) by tracking only necessary states

4. SPACE OPTIMIZATION TECHNIQUES:
   - Sliding window approach: keep only last k values
   - Circular buffer: use modular arithmetic
   - Deque-based approach: efficient insertion/deletion
   - Simple array shifting: most intuitive but slightly less efficient

5. TIME COMPLEXITY ANALYSIS:
   - Recursive: O(k^n) - k choices at each of n positions
   - Memoization/Tabulation: O(n*k) - n positions, k choices each
   - Space optimized: O(n*k) time, O(k) space

6. EDGE CASES TO CONSIDER:
   - k = 1 (only single steps allowed)
   - k >= n-1 (can jump directly to end)
   - Single stair (no movement needed)
   - Large height differences

7. GENERALIZATION INSIGHTS:
   - Shows how basic DP problems can be extended
   - Demonstrates handling variable number of choices
   - Pattern applicable to many similar problems

KEY TAKEAWAYS:
- Frog Jump with K distances generalizes the basic problem
- Time complexity increases from O(n) to O(n*k)
- Space can still be optimized to O(k) instead of O(n)
- Multiple valid approaches for space optimization
- Important to handle edge cases (k=1, k>=n, etc.)
- This pattern appears in many DP problems with multiple choices
- Always verify that all approaches give same results
*/
