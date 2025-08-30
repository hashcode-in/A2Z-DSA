#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: Print 1 to N using Recursion

CONCEPT:
Print numbers from 1 to N using recursion. This is a fundamental problem that teaches
how to use recursion for sequential number printing.

KEY INSIGHTS:
1. Base Case: When current number exceeds N, stop recursion
2. Recursive Case: Print current number and recurse with next number
3. Two main approaches: forward (1 to N) and reverse (N to 1 then print)

APPROACHES:
1. Forward Recursion: Print current, then recurse with next
2. Reverse Recursion: Recurse first, then print on return
3. Parameterized: Using additional parameter for current number
4. Functional: Return vector/string instead of printing
5. Tail Recursion: Optimized approach
*/

class Solution {
public:
    // APPROACH 1: Forward Recursion - Print current, then recurse
    // Time Complexity: O(n)
    // Space Complexity: O(n) - call stack depth
    // Reasoning: Each call prints one number and recurses
    void print1ToNForward(int n, int current = 1) {
        // Base case: if current exceeds n, stop
        if (current > n) {
            return;
        }
        
        // Print current number
        cout << current << " ";
        
        // Recursive call with next number
        print1ToNForward(n, current + 1);
    }
    
    // APPROACH 2: Reverse Recursion - Recurse first, then print
    // Time Complexity: O(n)
    // Space Complexity: O(n) - call stack depth
    // Reasoning: Goes to base case first, then prints while returning
    void print1ToNReverse(int n) {
        // Base case: if n is 0 or negative, stop
        if (n <= 0) {
            return;
        }
        
        // Recursive call first
        print1ToNReverse(n - 1);
        
        // Print current number after recursive call
        cout << n << " ";
    }
    
    // APPROACH 3: Functional Recursion - Return vector
    // Time Complexity: O(n)
    // Space Complexity: O(n) - call stack + vector storage
    // Reasoning: Builds result vector recursively
    vector<int> get1ToNVector(int n, int current = 1) {
        // Base case: if current exceeds n, return empty vector
        if (current > n) {
            return {};
        }
        
        // Get result from recursive call
        vector<int> result = get1ToNVector(n, current + 1);
        
        // Insert current number at beginning
        result.insert(result.begin(), current);
        
        return result;
    }
    
    // APPROACH 4: Optimized Functional - Build vector efficiently
    // Time Complexity: O(n)
    // Space Complexity: O(n) - call stack + vector storage
    // Reasoning: More efficient vector building
    void get1ToNVectorOptimized(int n, vector<int>& result, int current = 1) {
        // Base case: if current exceeds n, stop
        if (current > n) {
            return;
        }
        
        // Add current number to result
        result.push_back(current);
        
        // Recursive call with next number
        get1ToNVectorOptimized(n, result, current + 1);
    }
    
    // APPROACH 5: Tail Recursion - Last operation is recursive call
    // Time Complexity: O(n)
    // Space Complexity: O(n) - O(1) if tail call optimization available
    // Reasoning: Tail recursion can be optimized by compiler
    void print1ToNTailRecursion(int n, int current = 1) {
        // Base case: if current exceeds n, stop
        if (current > n) {
            return;
        }
        
        // Print current number
        cout << current << " ";
        
        // Tail recursive call
        print1ToNTailRecursion(n, current + 1);
    }
};

// Helper functions for demonstration
void demonstrateCallStack(int n, int current = 1, int depth = 0) {
    string indent(depth * 2, ' ');
    cout << indent << "Call: n=" << n << ", current=" << current << ", depth=" << depth << endl;
    
    if (current > n) {
        cout << indent << "Base case reached" << endl;
        return;
    }
    
    cout << indent << "Printing: " << current << endl;
    demonstrateCallStack(n, current + 1, depth + 1);
    cout << indent << "Returning from depth " << depth << endl;
}

// Test function
void runTests() {
    Solution sol;
    
    cout << "=== PRINT 1 TO N - COMPREHENSIVE TESTING ===\n\n";
    
    // Test Case 1: Forward recursion
    cout << "Test Case 1: Print 1 to 5 using forward recursion\n";
    sol.print1ToNForward(5);
    cout << "\n\n";
    
    // Test Case 2: Reverse recursion
    cout << "Test Case 2: Print 1 to 5 using reverse recursion\n";
    sol.print1ToNReverse(5);
    cout << "\n\n";
    
    // Test Case 3: Functional approach
    cout << "Test Case 3: Get 1 to 7 as vector\n";
    vector<int> result = sol.get1ToNVector(7);
    cout << "Vector: ";
    for (int num : result) {
        cout << num << " ";
    }
    cout << "\n\n";
    
    // Test Case 4: Optimized functional
    cout << "Test Case 4: Get 1 to 6 using optimized approach\n";
    vector<int> optimizedResult;
    sol.get1ToNVectorOptimized(6, optimizedResult);
    cout << "Optimized Vector: ";
    for (int num : optimizedResult) {
        cout << num << " ";
    }
    cout << "\n\n";
    
    // Test Case 5: Edge cases
    cout << "Test Case 5: Edge cases\n";
    cout << "n = 0: ";
    sol.print1ToNForward(0);
    cout << "(should print nothing)\n";
    
    cout << "n = 1: ";
    sol.print1ToNForward(1);
    cout << "\n";
    
    cout << "n = -1: ";
    sol.print1ToNReverse(-1);
    cout << "(should print nothing)\n\n";
}

int main() {
    runTests();
    
    // Call stack demonstration
    cout << "=== CALL STACK DEMONSTRATION ===\n";
    cout << "Demonstrating call stack for n=3:\n";
    demonstrateCallStack(3);
    cout << "\n";
    
    // Interactive testing
    cout << "=== INTERACTIVE TESTING ===\n";
    cout << "Enter N to print 1 to N (0 to exit): ";
    
    int n;
    Solution sol;
    
    while (cin >> n && n != 0) {
        if (n < 0) {
            cout << "Please enter a positive number.\n";
            continue;
        }
        
        cout << "\nChoose approach:\n";
        cout << "1. Forward recursion\n";
        cout << "2. Reverse recursion\n";
        cout << "3. Functional (vector)\n";
        cout << "Enter choice (1-3): ";
        
        int choice;
        cin >> choice;
        
        cout << "\nResult: ";
        switch (choice) {
            case 1:
                sol.print1ToNForward(n);
                break;
            case 2:
                sol.print1ToNReverse(n);
                break;
            case 3: {
                vector<int> result = sol.get1ToNVector(n);
                for (int num : result) {
                    cout << num << " ";
                }
                break;
            }
            default:
                cout << "Invalid choice, using forward recursion:\n";
                sol.print1ToNForward(n);
        }
        
        cout << "\n\nEnter another N (0 to exit): ";
    }
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:

1. TWO MAIN APPROACHES:
   - Forward: Print current, then recurse (intuitive)
   - Reverse: Recurse first, then print (uses call stack for ordering)

2. COMPLEXITY ANALYSIS:
   - Time: O(n) for all approaches
   - Space: O(n) due to call stack depth
   - Functional approaches use additional O(n) for result storage

3. WHEN TO USE EACH:
   - Forward: Most intuitive, direct approach
   - Reverse: Demonstrates call stack behavior
   - Functional: When you need to return result instead of printing

4. OPTIMIZATION CONSIDERATIONS:
   - Tail recursion can be optimized by compiler
   - For large n, iterative approach is more memory efficient
   - Functional approach with vector building can be expensive

5. COMMON VARIATIONS:
   - Print in reverse order (N to 1)
   - Print only even/odd numbers
   - Print with custom step size
   - Print in different formats

6. ERROR HANDLING:
   - Handle n <= 0 cases
   - Stack overflow for very large n
   - Input validation
*/
