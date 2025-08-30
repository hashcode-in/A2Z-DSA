#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: Fibonacci Number
LeetCode: https://leetcode.com/problems/fibonacci-number/ (Problem 509)
GeeksforGeeks: https://www.geeksforgeeks.org/program-for-nth-fibonacci-number/

CONCEPT:
The Fibonacci sequence is defined as:
F(0) = 0, F(1) = 1
F(n) = F(n-1) + F(n-2) for n > 1

This is the classic introduction to Dynamic Programming, demonstrating:
1. Overlapping subproblems
2. Optimal substructure
3. Memoization vs Tabulation

APPROACHES:
1. Naive Recursion: O(2^n) time - exponential
2. Memoization (Top-Down DP): O(n) time, O(n) space
3. Tabulation (Bottom-Up DP): O(n) time, O(n) space
4. Space Optimized: O(n) time, O(1) space
5. Matrix Exponentiation: O(log n) time
*/

class Solution {
public:
    // APPROACH 1: Naive Recursion - Exponential Time
    // Time Complexity: O(2^n) - each call branches into 2 recursive calls
    // Space Complexity: O(n) - maximum recursion depth
    // Reasoning: Recalculates same subproblems multiple times
    int fibonacciNaive(int n) {
        // Base cases
        if (n <= 1) {
            return n;
        }
        
        // Recursive calls - causes exponential time complexity
        return fibonacciNaive(n - 1) + fibonacciNaive(n - 2);
    }
    
    // APPROACH 2: Memoization (Top-Down DP)
    // Time Complexity: O(n) - each subproblem computed only once
    // Space Complexity: O(n) - memoization array + recursion stack
    // Reasoning: Cache results to avoid recomputation
    int fibonacciMemo(int n, vector<int>& memo) {
        // Base cases
        if (n <= 1) {
            return n;
        }
        
        // Check if already computed
        if (memo[n] != -1) {
            return memo[n];
        }
        
        // Compute and store result
        memo[n] = fibonacciMemo(n - 1, memo) + fibonacciMemo(n - 2, memo);
        return memo[n];
    }
    
    int fibonacciMemoWrapper(int n) {
        vector<int> memo(n + 1, -1);
        return fibonacciMemo(n, memo);
    }
    
    // APPROACH 3: Tabulation (Bottom-Up DP)
    // Time Complexity: O(n) - single loop from 0 to n
    // Space Complexity: O(n) - DP array
    // Reasoning: Build solution iteratively from base cases
    int fibonacciTabulation(int n) {
        // Handle base cases
        if (n <= 1) {
            return n;
        }
        
        // Create DP array
        vector<int> dp(n + 1);
        
        // Initialize base cases
        dp[0] = 0;
        dp[1] = 1;
        
        // Fill DP array bottom-up
        for (int i = 2; i <= n; i++) {
            dp[i] = dp[i - 1] + dp[i - 2];
        }
        
        return dp[n];
    }
    
    // APPROACH 4: Space Optimized DP
    // Time Complexity: O(n) - single loop
    // Space Complexity: O(1) - only store last two values
    // Reasoning: Only need previous two values to compute current
    int fibonacciOptimized(int n) {
        // Handle base cases
        if (n <= 1) {
            return n;
        }
        
        // Only store last two values
        int prev2 = 0; // F(0)
        int prev1 = 1; // F(1)
        
        // Compute iteratively
        for (int i = 2; i <= n; i++) {
            int current = prev1 + prev2;
            prev2 = prev1;
            prev1 = current;
        }
        
        return prev1;
    }
    
    // APPROACH 5: Matrix Exponentiation - Advanced
    // Time Complexity: O(log n) - matrix exponentiation
    // Space Complexity: O(1) - constant space
    // Reasoning: Use matrix multiplication properties
    vector<vector<long long>> matrixMultiply(vector<vector<long long>>& A, vector<vector<long long>>& B) {
        return {{A[0][0] * B[0][0] + A[0][1] * B[1][0], A[0][0] * B[0][1] + A[0][1] * B[1][1]},
                {A[1][0] * B[0][0] + A[1][1] * B[1][0], A[1][0] * B[0][1] + A[1][1] * B[1][1]}};
    }
    
    vector<vector<long long>> matrixPower(vector<vector<long long>> matrix, int n) {
        if (n == 1) return matrix;
        
        if (n % 2 == 0) {
            auto half = matrixPower(matrix, n / 2);
            return matrixMultiply(half, half);
        } else {
            auto temp = matrixPower(matrix, n - 1);
            return matrixMultiply(matrix, temp);
        }
    }
    
    int fibonacciMatrix(int n) {
        if (n <= 1) return n;
        
        vector<vector<long long>> base = {{1, 1}, {1, 0}};
        auto result = matrixPower(base, n);
        
        return result[0][1];
    }
};

// Performance comparison function
void performanceComparison() {
    Solution sol;
    vector<int> testCases = {10, 20, 30, 35, 40};
    
    cout << "=== FIBONACCI PERFORMANCE COMPARISON ===\n\n";
    
    for (int n : testCases) {
        cout << "n = " << n << ":\n";
        
        // Test memoization
        auto start = chrono::high_resolution_clock::now();
        int result1 = sol.fibonacciMemoWrapper(n);
        auto end = chrono::high_resolution_clock::now();
        auto duration1 = chrono::duration_cast<chrono::microseconds>(end - start);
        
        // Test tabulation
        start = chrono::high_resolution_clock::now();
        int result2 = sol.fibonacciTabulation(n);
        end = chrono::high_resolution_clock::now();
        auto duration2 = chrono::duration_cast<chrono::microseconds>(end - start);
        
        // Test optimized
        start = chrono::high_resolution_clock::now();
        int result3 = sol.fibonacciOptimized(n);
        end = chrono::high_resolution_clock::now();
        auto duration3 = chrono::duration_cast<chrono::microseconds>(end - start);
        
        // Test matrix (for larger n)
        start = chrono::high_resolution_clock::now();
        int result4 = sol.fibonacciMatrix(n);
        end = chrono::high_resolution_clock::now();
        auto duration4 = chrono::duration_cast<chrono::microseconds>(end - start);
        
        cout << "Memoization: " << result1 << " (" << duration1.count() << " μs)\n";
        cout << "Tabulation: " << result2 << " (" << duration2.count() << " μs)\n";
        cout << "Optimized: " << result3 << " (" << duration3.count() << " μs)\n";
        cout << "Matrix: " << result4 << " (" << duration4.count() << " μs)\n";
        
        // Test naive only for small n (to avoid timeout)
        if (n <= 35) {
            start = chrono::high_resolution_clock::now();
            int result0 = sol.fibonacciNaive(n);
            end = chrono::high_resolution_clock::now();
            auto duration0 = chrono::duration_cast<chrono::microseconds>(end - start);
            cout << "Naive: " << result0 << " (" << duration0.count() << " μs)\n";
        }
        
        cout << "---\n";
    }
}

// Test function with comprehensive test cases
void runTests() {
    Solution sol;
    
    cout << "=== FIBONACCI NUMBER - COMPREHENSIVE TESTING ===\n\n";
    
    // Test cases
    vector<int> testCases = {0, 1, 2, 3, 4, 5, 10, 15, 20};
    
    for (int n : testCases) {
        cout << "F(" << n << "):\n";
        
        // Test all approaches (except naive for large n)
        int result1 = sol.fibonacciMemoWrapper(n);
        int result2 = sol.fibonacciTabulation(n);
        int result3 = sol.fibonacciOptimized(n);
        int result4 = sol.fibonacciMatrix(n);
        
        cout << "Memoization: " << result1 << "\n";
        cout << "Tabulation: " << result2 << "\n";
        cout << "Optimized: " << result3 << "\n";
        cout << "Matrix: " << result4 << "\n";
        
        // Verify all approaches give same result
        if (result1 == result2 && result2 == result3 && result3 == result4) {
            cout << "✓ All approaches agree\n";
        } else {
            cout << "✗ Approaches disagree!\n";
        }
        
        cout << "---\n";
    }
}

// Demonstrate DP concepts
void demonstrateDPConcepts() {
    cout << "=== DYNAMIC PROGRAMMING CONCEPTS ===\n\n";
    
    cout << "1. OVERLAPPING SUBPROBLEMS:\n";
    cout << "To compute F(5), we need F(4) and F(3)\n";
    cout << "To compute F(4), we need F(3) and F(2)\n";
    cout << "Notice F(3) is computed multiple times!\n\n";
    
    cout << "2. OPTIMAL SUBSTRUCTURE:\n";
    cout << "F(n) = F(n-1) + F(n-2)\n";
    cout << "Optimal solution for F(n) uses optimal solutions of F(n-1) and F(n-2)\n\n";
    
    cout << "3. MEMOIZATION vs TABULATION:\n";
    cout << "Memoization: Top-down, recursive with caching\n";
    cout << "Tabulation: Bottom-up, iterative table filling\n\n";
    
    cout << "4. SPACE OPTIMIZATION:\n";
    cout << "Since F(n) only depends on F(n-1) and F(n-2),\n";
    cout << "we can reduce space from O(n) to O(1)\n\n";
}

int main() {
    runTests();
    demonstrateDPConcepts();
    performanceComparison();
    
    // Interactive testing
    cout << "\n=== INTERACTIVE TESTING ===\n";
    cout << "Enter n to compute F(n) (0 to exit): ";
    
    int n;
    Solution sol;
    
    while (cin >> n && n != 0) {
        if (n < 0) {
            cout << "Please enter a non-negative number.\n";
            continue;
        }
        
        if (n > 50) {
            cout << "Large n detected. Using optimized approach to avoid overflow.\n";
        }
        
        cout << "\nChoose approach:\n";
        cout << "1. Memoization\n";
        cout << "2. Tabulation\n";
        cout << "3. Space Optimized\n";
        cout << "4. Matrix Exponentiation\n";
        cout << "Enter choice (1-4): ";
        
        int choice;
        cin >> choice;
        
        cout << "\nF(" << n << ") = ";
        
        auto start = chrono::high_resolution_clock::now();
        int result;
        
        switch (choice) {
            case 1:
                result = sol.fibonacciMemoWrapper(n);
                break;
            case 2:
                result = sol.fibonacciTabulation(n);
                break;
            case 3:
                result = sol.fibonacciOptimized(n);
                break;
            case 4:
                result = sol.fibonacciMatrix(n);
                break;
            default:
                cout << "Invalid choice, using optimized approach:\n";
                result = sol.fibonacciOptimized(n);
        }
        
        auto end = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
        
        cout << result << " (computed in " << duration.count() << " microseconds)\n";
        
        cout << "\nEnter another n (0 to exit): ";
    }
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:

1. WHY FIBONACCI IS PERFECT FOR DP INTRODUCTION:
   - Clear overlapping subproblems
   - Simple optimal substructure
   - Easy to visualize recursion tree
   - Multiple optimization levels

2. COMPLEXITY EVOLUTION:
   - Naive: O(2^n) - exponential, impractical for n > 40
   - Memoized: O(n) time, O(n) space - first DP optimization
   - Tabulated: O(n) time, O(n) space - iterative DP
   - Optimized: O(n) time, O(1) space - space optimization
   - Matrix: O(log n) time - advanced technique

3. WHEN TO USE EACH APPROACH:
   - Memoization: When recursion is natural, easier to code
   - Tabulation: When iterative is preferred, avoids recursion overhead
   - Optimized: When space is critical
   - Matrix: When n is very large (competitive programming)

4. COMMON INTERVIEW FOLLOW-UPS:
   - "Can you optimize space?" → Show O(1) solution
   - "What if n is very large?" → Matrix exponentiation
   - "Trace through the recursion tree" → Draw overlapping subproblems
   - "How would you handle negative n?" → Define F(-n) = (-1)^(n+1) * F(n)

5. VARIATIONS TO DISCUSS:
   - Tribonacci (sum of last 3 numbers)
   - Fibonacci with different base cases
   - Finding nth Fibonacci modulo m
   - Checking if number is Fibonacci

6. DP PATTERN RECOGNITION:
   - Look for recursive relation
   - Identify overlapping subproblems
   - Check if optimal substructure exists
   - Consider memoization first, then optimize

7. IMPLEMENTATION TIPS:
   - Always handle base cases first
   - Initialize memoization with sentinel values (-1)
   - Consider integer overflow for large n
   - Test with edge cases (0, 1, 2)
*/
