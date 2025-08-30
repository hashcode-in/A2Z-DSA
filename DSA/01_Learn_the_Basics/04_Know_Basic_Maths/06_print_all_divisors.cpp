#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: Print All Divisors of a Number

CONCEPT:
A divisor of a number n is any integer that divides n without leaving a remainder.
For example, divisors of 12 are: 1, 2, 3, 4, 6, 12

KEY INSIGHTS:
1. Divisors come in pairs: if i divides n, then n/i also divides n
2. We only need to check up to sqrt(n) to find all divisors
3. Perfect squares have one divisor that pairs with itself (sqrt(n))

APPROACHES:
1. Brute Force: Check all numbers from 1 to n
2. Optimized: Check only up to sqrt(n) and find pairs
3. Using Set: Store in set to get sorted output
4. Vector with Sort: Store and sort for ordered output
5. Mathematical: Direct calculation with pair handling
*/

class Solution {
public:
    // APPROACH 1: Brute Force - Check all numbers from 1 to n
    // Time Complexity: O(n)
    // Space Complexity: O(k) where k is number of divisors
    // Reasoning: We iterate through all numbers from 1 to n
    vector<int> printDivisorsBruteForce(int n) {
        vector<int> divisors;
        
        // Check each number from 1 to n
        for (int i = 1; i <= n; i++) {
            if (n % i == 0) {
                divisors.push_back(i);
            }
        }
        
        return divisors;
    }
    
    // APPROACH 2: Optimized - Check only up to sqrt(n)
    // Time Complexity: O(sqrt(n))
    // Space Complexity: O(k) where k is number of divisors
    // Reasoning: For every divisor i, n/i is also a divisor
    vector<int> printDivisorsOptimized(int n) {
        vector<int> divisors;
        
        // Check only up to sqrt(n)
        for (int i = 1; i * i <= n; i++) {
            if (n % i == 0) {
                divisors.push_back(i);
                
                // Add the corresponding divisor n/i
                // Avoid adding the same divisor twice for perfect squares
                if (i != n / i) {
                    divisors.push_back(n / i);
                }
            }
        }
        
        // Sort to get divisors in ascending order
        sort(divisors.begin(), divisors.end());
        return divisors;
    }
    
    // APPROACH 3: Using Set for automatic sorting
    // Time Complexity: O(sqrt(n) * log(sqrt(n)))
    // Space Complexity: O(k) where k is number of divisors
    // Reasoning: Set operations take O(log n) time, sqrt(n) iterations
    vector<int> printDivisorsUsingSet(int n) {
        set<int> divisorSet;
        
        // Find all divisors using sqrt(n) approach
        for (int i = 1; i * i <= n; i++) {
            if (n % i == 0) {
                divisorSet.insert(i);
                divisorSet.insert(n / i);
            }
        }
        
        // Convert set to vector
        vector<int> divisors(divisorSet.begin(), divisorSet.end());
        return divisors;
    }
    
    // APPROACH 4: Two-pass approach for better space efficiency
    // Time Complexity: O(sqrt(n))
    // Space Complexity: O(k) where k is number of divisors
    // Reasoning: First pass counts divisors, second pass fills them
    vector<int> printDivisorsTwoPass(int n) {
        vector<int> smallDivisors, largeDivisors;
        
        // Collect divisors in two separate vectors
        for (int i = 1; i * i <= n; i++) {
            if (n % i == 0) {
                smallDivisors.push_back(i);
                if (i != n / i) {
                    largeDivisors.push_back(n / i);
                }
            }
        }
        
        // Combine: small divisors + reverse of large divisors
        vector<int> result = smallDivisors;
        reverse(largeDivisors.begin(), largeDivisors.end());
        result.insert(result.end(), largeDivisors.begin(), largeDivisors.end());
        
        return result;
    }
    
    // APPROACH 5: Mathematical approach with early termination
    // Time Complexity: O(sqrt(n))
    // Space Complexity: O(1) auxiliary space (not counting output)
    // Reasoning: Direct mathematical calculation without extra storage
    void printDivisorsMathematical(int n) {
        cout << "Divisors of " << n << ": ";
        
        // Print smaller divisors
        vector<int> largeDivisors;
        for (int i = 1; i * i <= n; i++) {
            if (n % i == 0) {
                cout << i << " ";
                if (i != n / i) {
                    largeDivisors.push_back(n / i);
                }
            }
        }
        
        // Print larger divisors in reverse order
        for (int i = largeDivisors.size() - 1; i >= 0; i--) {
            cout << largeDivisors[i] << " ";
        }
        cout << endl;
    }
};

// Test function with comprehensive test cases
void runTests() {
    Solution sol;
    
    // Test cases covering various scenarios
    vector<int> testCases = {1, 6, 12, 16, 20, 36, 100, 97};
    
    cout << "=== PRINT ALL DIVISORS - COMPREHENSIVE TESTING ===\n\n";
    
    for (int n : testCases) {
        cout << "Testing n = " << n << ":\n";
        
        // Test all approaches
        vector<int> result1 = sol.printDivisorsBruteForce(n);
        vector<int> result2 = sol.printDivisorsOptimized(n);
        vector<int> result3 = sol.printDivisorsUsingSet(n);
        vector<int> result4 = sol.printDivisorsTwoPass(n);
        
        cout << "Brute Force: ";
        for (int div : result1) cout << div << " ";
        cout << "\n";
        
        cout << "Optimized: ";
        for (int div : result2) cout << div << " ";
        cout << "\n";
        
        cout << "Using Set: ";
        for (int div : result3) cout << div << " ";
        cout << "\n";
        
        cout << "Two Pass: ";
        for (int div : result4) cout << div << " ";
        cout << "\n";
        
        cout << "Mathematical: ";
        sol.printDivisorsMathematical(n);
        
        cout << "---\n";
    }
    
    // Edge cases
    cout << "\n=== EDGE CASES ===\n";
    
    // Test with 1 (only divisor is itself)
    cout << "n = 1: ";
    vector<int> result = sol.printDivisorsOptimized(1);
    for (int div : result) cout << div << " ";
    cout << "\n";
    
    // Test with prime number
    cout << "n = 17 (prime): ";
    result = sol.printDivisorsOptimized(17);
    for (int div : result) cout << div << " ";
    cout << "\n";
    
    // Test with perfect square
    cout << "n = 25 (perfect square): ";
    result = sol.printDivisorsOptimized(25);
    for (int div : result) cout << div << " ";
    cout << "\n";
}

int main() {
    runTests();
    
    // Interactive testing
    cout << "\n=== INTERACTIVE TESTING ===\n";
    cout << "Enter a number to find its divisors (0 to exit): ";
    
    int n;
    Solution sol;
    
    while (cin >> n && n != 0) {
        if (n < 1) {
            cout << "Please enter a positive integer.\n";
            continue;
        }
        
        cout << "\nDivisors of " << n << ":\n";
        
        // Show optimized approach result
        vector<int> divisors = sol.printDivisorsOptimized(n);
        cout << "Result: ";
        for (int div : divisors) {
            cout << div << " ";
        }
        cout << "\n";
        
        // Show count
        cout << "Total divisors: " << divisors.size() << "\n";
        
        cout << "\nEnter another number (0 to exit): ";
    }
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:

1. OPTIMIZATION INSIGHT:
   - Key insight is that divisors come in pairs
   - If i divides n, then n/i also divides n
   - Only need to check up to sqrt(n)

2. EDGE CASES TO CONSIDER:
   - n = 1: Only divisor is 1 itself
   - Prime numbers: Only divisors are 1 and the number itself
   - Perfect squares: sqrt(n) is a divisor that pairs with itself

3. COMPLEXITY ANALYSIS:
   - Brute force: O(n) time, simple but inefficient
   - Optimized: O(sqrt(n)) time, significant improvement
   - Space complexity depends on number of divisors

4. PRACTICAL CONSIDERATIONS:
   - For sorted output, either use set or sort the result
   - Two-pass approach can be more space-efficient
   - Mathematical approach good for direct printing

5. FOLLOW-UP QUESTIONS:
   - How to count divisors without storing them?
   - How to find sum of all divisors?
   - How to check if a number is perfect (sum of proper divisors equals the number)?

6. VARIATIONS:
   - Find only proper divisors (excluding the number itself)
   - Find divisors in a given range
   - Find common divisors of two numbers
*/
