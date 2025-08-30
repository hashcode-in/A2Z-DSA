#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: Climbing Stairs
LeetCode: https://leetcode.com/problems/climbing-stairs/ (Problem 70)
GeeksforGeeks: https://www.geeksforgeeks.org/count-ways-reach-nth-stair/

CONCEPT:
You are climbing a staircase. It takes n steps to reach the top.
Each time you can either climb 1 or 2 steps. In how many distinct ways can you climb to the top?

This is essentially Fibonacci in disguise:
- To reach step n, you can come from step (n-1) with 1 step, or step (n-2) with 2 steps
- ways(n) = ways(n-1) + ways(n-2)
- Base cases: ways(1) = 1, ways(2) = 2

APPROACHES:
1. Recursive: O(2^n) time - exponential
2. Memoization: O(n) time, O(n) space
3. Tabulation: O(n) time, O(n) space
4. Space Optimized: O(n) time, O(1) space
5. Mathematical: Direct Fibonacci formula
*/

class Solution {
public:
    // APPROACH 1: Naive Recursion
    // Time Complexity: O(2^n) - exponential branching
    // Space Complexity: O(n) - recursion stack depth
    // Reasoning: Each call branches into 2 recursive calls
    int climbStairsRecursive(int n) {
        // Base cases
        if (n <= 2) {
            return n;
        }
        
        // Recursive relation: ways(n) = ways(n-1) + ways(n-2)
        return climbStairsRecursive(n - 1) + climbStairsRecursive(n - 2);
    }
    
    // APPROACH 2: Memoization (Top-Down DP)
    // Time Complexity: O(n) - each subproblem computed once
    // Space Complexity: O(n) - memoization array + recursion stack
    // Reasoning: Cache results to avoid recomputation
    int climbStairsMemo(int n, vector<int>& memo) {
        // Base cases
        if (n <= 2) {
            return n;
        }
        
        // Check if already computed
        if (memo[n] != -1) {
            return memo[n];
        }
        
        // Compute and store result
        memo[n] = climbStairsMemo(n - 1, memo) + climbStairsMemo(n - 2, memo);
        return memo[n];
    }
    
    int climbStairsMemoWrapper(int n) {
        vector<int> memo(n + 1, -1);
        return climbStairsMemo(n, memo);
    }
    
    // APPROACH 3: Tabulation (Bottom-Up DP)
    // Time Complexity: O(n) - single loop
    // Space Complexity: O(n) - DP array
    // Reasoning: Build solution iteratively from base cases
    int climbStairsTabulation(int n) {
        // Handle base cases
        if (n <= 2) {
            return n;
        }
        
        // Create DP array
        vector<int> dp(n + 1);
        
        // Initialize base cases
        dp[1] = 1;
        dp[2] = 2;
        
        // Fill DP array bottom-up
        for (int i = 3; i <= n; i++) {
            dp[i] = dp[i - 1] + dp[i - 2];
        }
        
        return dp[n];
    }
    
    // APPROACH 4: Space Optimized DP
    // Time Complexity: O(n) - single loop
    // Space Complexity: O(1) - only store last two values
    // Reasoning: Only need previous two values to compute current
    int climbStairsOptimized(int n) {
        // Handle base cases
        if (n <= 2) {
            return n;
        }
        
        // Only store last two values
        int prev2 = 1; // ways(1)
        int prev1 = 2; // ways(2)
        
        // Compute iteratively
        for (int i = 3; i <= n; i++) {
            int current = prev1 + prev2;
            prev2 = prev1;
            prev1 = current;
        }
        
        return prev1;
    }
    
    // APPROACH 5: Mathematical Formula (Fibonacci)
    // Time Complexity: O(log n) - matrix exponentiation
    // Space Complexity: O(1) - constant space
    // Reasoning: Use Fibonacci formula since ways(n) = F(n+1)
    int climbStairsMath(int n) {
        if (n <= 2) return n;
        
        // Golden ratio approach for Fibonacci
        double phi = (1 + sqrt(5)) / 2;
        double psi = (1 - sqrt(5)) / 2;
        
        // F(n+1) = (phi^(n+1) - psi^(n+1)) / sqrt(5)
        return round((pow(phi, n + 1) - pow(psi, n + 1)) / sqrt(5));
    }
};

// Extended version: Climbing stairs with variable steps
class ExtendedSolution {
public:
    // PROBLEM VARIATION: You can climb 1, 2, or 3 steps at a time
    // Time Complexity: O(n) - single loop
    // Space Complexity: O(n) - DP array
    int climbStairsVariableSteps(int n, vector<int>& steps) {
        if (n == 0) return 1;
        if (n < 0) return 0;
        
        vector<int> dp(n + 1, 0);
        dp[0] = 1; // Base case: 1 way to stay at ground
        
        for (int i = 1; i <= n; i++) {
            for (int step : steps) {
                if (i >= step) {
                    dp[i] += dp[i - step];
                }
            }
        }
        
        return dp[n];
    }
    
    // PROBLEM VARIATION: Minimum cost climbing stairs
    // LeetCode: https://leetcode.com/problems/min-cost-climbing-stairs/ (Problem 746)
    int minCostClimbingStairs(vector<int>& cost) {
        int n = cost.size();
        if (n <= 2) return min(cost[0], cost[1]);
        
        // dp[i] = minimum cost to reach step i
        vector<int> dp(n + 1);
        dp[0] = cost[0];
        dp[1] = cost[1];
        
        for (int i = 2; i <= n; i++) {
            int currentCost = (i == n) ? 0 : cost[i];
            dp[i] = currentCost + min(dp[i - 1], dp[i - 2]);
        }
        
        return dp[n];
    }
    
    // Space optimized version of min cost climbing
    int minCostClimbingStairsOptimized(vector<int>& cost) {
        int n = cost.size();
        int prev2 = cost[0];
        int prev1 = cost[1];
        
        for (int i = 2; i < n; i++) {
            int current = cost[i] + min(prev1, prev2);
            prev2 = prev1;
            prev1 = current;
        }
        
        return min(prev1, prev2);
    }
};

// Test function with comprehensive test cases
void runTests() {
    Solution sol;
    ExtendedSolution extSol;
    
    cout << "=== CLIMBING STAIRS - COMPREHENSIVE TESTING ===\n\n";
    
    // Test cases for basic climbing stairs
    vector<int> testCases = {1, 2, 3, 4, 5, 10, 15, 20};
    
    for (int n : testCases) {
        cout << "Climbing " << n << " stairs:\n";
        
        // Test all approaches
        int result1 = sol.climbStairsMemoWrapper(n);
        int result2 = sol.climbStairsTabulation(n);
        int result3 = sol.climbStairsOptimized(n);
        int result4 = sol.climbStairsMath(n);
        
        cout << "Memoization: " << result1 << "\n";
        cout << "Tabulation: " << result2 << "\n";
        cout << "Optimized: " << result3 << "\n";
        cout << "Mathematical: " << result4 << "\n";
        
        // Verify all approaches give same result
        if (result1 == result2 && result2 == result3 && result3 == result4) {
            cout << "✓ All approaches agree\n";
        } else {
            cout << "✗ Approaches disagree!\n";
        }
        
        cout << "---\n";
    }
    
    // Test variable steps
    cout << "\n=== VARIABLE STEPS TESTING ===\n";
    vector<int> steps = {1, 2, 3}; // Can climb 1, 2, or 3 steps
    for (int n = 1; n <= 5; n++) {
        int ways = extSol.climbStairsVariableSteps(n, steps);
        cout << "Ways to climb " << n << " stairs with steps {1,2,3}: " << ways << "\n";
    }
    
    // Test min cost climbing
    cout << "\n=== MIN COST CLIMBING TESTING ===\n";
    vector<vector<int>> costTests = {
        {10, 15, 20},
        {1, 100, 1, 1, 1, 100, 1, 1, 100, 1},
        {0, 2, 2, 1}
    };
    
    for (auto& cost : costTests) {
        int minCost1 = extSol.minCostClimbingStairs(cost);
        int minCost2 = extSol.minCostClimbingStairsOptimized(cost);
        
        cout << "Cost array: ";
        for (int c : cost) cout << c << " ";
        cout << "\nMin cost: " << minCost1 << " (optimized: " << minCost2 << ")\n";
        cout << "---\n";
    }
}

// Performance comparison
void performanceComparison() {
    Solution sol;
    vector<int> testSizes = {20, 30, 35, 40};
    
    cout << "=== PERFORMANCE COMPARISON ===\n\n";
    
    for (int n : testSizes) {
        cout << "n = " << n << ":\n";
        
        // Test different approaches
        auto start = chrono::high_resolution_clock::now();
        int result1 = sol.climbStairsMemoWrapper(n);
        auto end = chrono::high_resolution_clock::now();
        auto duration1 = chrono::duration_cast<chrono::microseconds>(end - start);
        
        start = chrono::high_resolution_clock::now();
        int result2 = sol.climbStairsOptimized(n);
        end = chrono::high_resolution_clock::now();
        auto duration2 = chrono::duration_cast<chrono::microseconds>(end - start);
        
        start = chrono::high_resolution_clock::now();
        int result3 = sol.climbStairsMath(n);
        end = chrono::high_resolution_clock::now();
        auto duration3 = chrono::duration_cast<chrono::microseconds>(end - start);
        
        cout << "Memoization: " << result1 << " (" << duration1.count() << " μs)\n";
        cout << "Optimized: " << result2 << " (" << duration2.count() << " μs)\n";
        cout << "Mathematical: " << result3 << " (" << duration3.count() << " μs)\n";
        
        // Test recursive only for small n
        if (n <= 35) {
            start = chrono::high_resolution_clock::now();
            int result0 = sol.climbStairsRecursive(n);
            end = chrono::high_resolution_clock::now();
            auto duration0 = chrono::duration_cast<chrono::microseconds>(end - start);
            cout << "Recursive: " << result0 << " (" << duration0.count() << " μs)\n";
        }
        
        cout << "---\n";
    }
}

// Demonstrate problem variations
void demonstrateVariations() {
    cout << "=== CLIMBING STAIRS VARIATIONS ===\n\n";
    
    cout << "1. BASIC PROBLEM:\n";
    cout << "Can climb 1 or 2 steps at a time\n";
    cout << "ways(n) = ways(n-1) + ways(n-2)\n\n";
    
    cout << "2. VARIABLE STEPS:\n";
    cout << "Can climb 1, 2, or 3 steps at a time\n";
    cout << "ways(n) = ways(n-1) + ways(n-2) + ways(n-3)\n\n";
    
    cout << "3. MIN COST CLIMBING:\n";
    cout << "Each step has a cost, find minimum cost to reach top\n";
    cout << "cost(n) = min(cost(n-1), cost(n-2)) + current_cost\n\n";
    
    cout << "4. FIBONACCI CONNECTION:\n";
    cout << "Climbing stairs ways(n) = Fibonacci(n+1)\n";
    cout << "This is because the recurrence relation is identical\n\n";
}

int main() {
    runTests();
    performanceComparison();
    demonstrateVariations();
    
    // Interactive testing
    cout << "\n=== INTERACTIVE TESTING ===\n";
    cout << "Enter number of stairs to climb (0 to exit): ";
    
    int n;
    Solution sol;
    ExtendedSolution extSol;
    
    while (cin >> n && n != 0) {
        if (n < 0) {
            cout << "Please enter a positive number.\n";
            continue;
        }
        
        cout << "\nChoose problem type:\n";
        cout << "1. Basic climbing stairs (1 or 2 steps)\n";
        cout << "2. Variable steps (1, 2, or 3 steps)\n";
        cout << "3. Min cost climbing (enter costs)\n";
        cout << "Enter choice (1-3): ";
        
        int choice;
        cin >> choice;
        
        switch (choice) {
            case 1: {
                cout << "\nChoose approach:\n";
                cout << "1. Memoization  2. Tabulation  3. Optimized  4. Mathematical\n";
                cout << "Enter choice: ";
                int approach;
                cin >> approach;
                
                int result;
                switch (approach) {
                    case 1: result = sol.climbStairsMemoWrapper(n); break;
                    case 2: result = sol.climbStairsTabulation(n); break;
                    case 3: result = sol.climbStairsOptimized(n); break;
                    case 4: result = sol.climbStairsMath(n); break;
                    default: result = sol.climbStairsOptimized(n);
                }
                
                cout << "Ways to climb " << n << " stairs: " << result << "\n";
                break;
            }
            case 2: {
                vector<int> steps = {1, 2, 3};
                int result = extSol.climbStairsVariableSteps(n, steps);
                cout << "Ways to climb " << n << " stairs with steps {1,2,3}: " << result << "\n";
                break;
            }
            case 3: {
                cout << "Enter " << n << " costs: ";
                vector<int> costs(n);
                for (int i = 0; i < n; i++) {
                    cin >> costs[i];
                }
                int minCost = extSol.minCostClimbingStairsOptimized(costs);
                cout << "Minimum cost to climb: " << minCost << "\n";
                break;
            }
            default:
                cout << "Invalid choice\n";
        }
        
        cout << "\nEnter another number (0 to exit): ";
    }
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:

1. PROBLEM RECOGNITION:
   - This is Fibonacci in disguise
   - Key insight: ways(n) = ways(n-1) + ways(n-2)
   - Always look for recurrence relations

2. WHY THIS IS IMPORTANT:
   - Classic DP introduction problem
   - Appears in many variations
   - Tests understanding of optimization techniques
   - Common in phone screens and onsite interviews

3. COMPLEXITY EVOLUTION:
   - Recursive: O(2^n) - exponential, impractical
   - Memoized: O(n) time, O(n) space - first optimization
   - Tabulated: O(n) time, O(n) space - iterative approach
   - Optimized: O(n) time, O(1) space - space optimization
   - Mathematical: O(log n) time - advanced technique

4. COMMON VARIATIONS:
   - Variable step sizes (1, 2, 3 steps)
   - Minimum cost climbing stairs
   - Maximum ways with constraints
   - Climbing stairs with obstacles

5. INTERVIEW FOLLOW-UPS:
   - "What if you can climb 1, 2, or 3 steps?" → Extend recurrence
   - "What if each step has a cost?" → Min cost variation
   - "Can you optimize space?" → Show O(1) solution
   - "What's the connection to Fibonacci?" → Explain relationship

6. IMPLEMENTATION TIPS:
   - Handle base cases carefully (n=1, n=2)
   - Consider integer overflow for large n
   - Space optimization is often asked
   - Test with small examples first

7. PROBLEM PATTERN:
   - Count number of ways → Usually DP
   - Recurrence relation → Look for overlapping subproblems
   - Optimization → Consider space/time tradeoffs

8. REAL-WORLD APPLICATIONS:
   - Path counting in grids
   - Sequence generation problems
   - Resource allocation problems
   - Game theory scenarios
*/
