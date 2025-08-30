#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: Check if a Number is Prime

CONCEPT:
A prime number is a natural number greater than 1 that has no positive divisors 
other than 1 and itself. Examples: 2, 3, 5, 7, 11, 13, 17, 19, 23...

KEY INSIGHTS:
1. 1 is not considered a prime number
2. 2 is the only even prime number
3. We only need to check divisors up to sqrt(n)
4. We can skip even numbers after checking for 2

APPROACHES:
1. Brute Force: Check all numbers from 2 to n-1
2. Optimized: Check only up to sqrt(n)
3. Skip Even Numbers: Check 2, then only odd numbers
4. 6k±1 Optimization: All primes > 3 are of form 6k±1
5. Sieve of Eratosthenes: For multiple queries
*/

class Solution {
public:
    // APPROACH 1: Brute Force - Check all numbers from 2 to n-1
    // Time Complexity: O(n)
    // Space Complexity: O(1)
    // Reasoning: We check every number from 2 to n-1 for divisibility
    bool isPrimeBruteForce(int n) {
        // Handle edge cases
        if (n <= 1) return false;
        if (n == 2) return true;
        if (n % 2 == 0) return false;
        
        // Check all odd numbers from 3 to n-1
        for (int i = 3; i < n; i += 2) {
            if (n % i == 0) {
                return false;
            }
        }
        
        return true;
    }
    
    // APPROACH 2: Optimized - Check only up to sqrt(n)
    // Time Complexity: O(sqrt(n))
    // Space Complexity: O(1)
    // Reasoning: If n has a divisor > sqrt(n), it must have a corresponding divisor < sqrt(n)
    bool isPrimeOptimized(int n) {
        // Handle edge cases
        if (n <= 1) return false;
        if (n <= 3) return true;
        if (n % 2 == 0 || n % 3 == 0) return false;
        
        // Check for divisors from 5 to sqrt(n)
        for (int i = 5; i * i <= n; i += 6) {
            if (n % i == 0 || n % (i + 2) == 0) {
                return false;
            }
        }
        
        return true;
    }
    
    // APPROACH 3: Skip Even Numbers - More systematic approach
    // Time Complexity: O(sqrt(n))
    // Space Complexity: O(1)
    // Reasoning: After checking 2, we only need to check odd numbers
    bool isPrimeSkipEven(int n) {
        // Handle edge cases
        if (n <= 1) return false;
        if (n == 2) return true;
        if (n % 2 == 0) return false;
        
        // Check only odd divisors up to sqrt(n)
        for (int i = 3; i * i <= n; i += 2) {
            if (n % i == 0) {
                return false;
            }
        }
        
        return true;
    }
    
    // APPROACH 4: 6k±1 Optimization - All primes > 3 are of form 6k±1
    // Time Complexity: O(sqrt(n)/3)
    // Space Complexity: O(1)
    // Reasoning: All primes > 3 can be written as 6k±1
    bool isPrime6kOptimization(int n) {
        // Handle small cases
        if (n <= 1) return false;
        if (n <= 3) return true;
        if (n % 2 == 0 || n % 3 == 0) return false;
        
        // All primes > 3 are of the form 6k±1
        // So we only check numbers of form 6k-1 and 6k+1
        for (int i = 5; i * i <= n; i += 6) {
            if (n % i == 0 || n % (i + 2) == 0) {
                return false;
            }
        }
        
        return true;
    }
    
    // APPROACH 5: Using STL for mathematical functions
    // Time Complexity: O(sqrt(n))
    // Space Complexity: O(1)
    // Reasoning: Uses sqrt function for cleaner code
    bool isPrimeUsingSTL(int n) {
        if (n <= 1) return false;
        if (n <= 3) return true;
        if (n % 2 == 0 || n % 3 == 0) return false;
        
        int limit = sqrt(n);
        for (int i = 5; i <= limit; i += 6) {
            if (n % i == 0 || n % (i + 2) == 0) {
                return false;
            }
        }
        
        return true;
    }
};

// Sieve of Eratosthenes for multiple prime queries
class PrimeSieve {
private:
    vector<bool> sieve;
    int maxN;
    
public:
    // APPROACH 6: Sieve of Eratosthenes - For multiple queries
    // Time Complexity: O(n log log n) for preprocessing, O(1) for each query
    // Space Complexity: O(n)
    // Reasoning: Precompute all primes up to n, then answer queries in O(1)
    PrimeSieve(int n) : maxN(n) {
        sieve.assign(n + 1, true);
        sieve[0] = sieve[1] = false;
        
        for (int i = 2; i * i <= n; i++) {
            if (sieve[i]) {
                // Mark all multiples of i as non-prime
                for (int j = i * i; j <= n; j += i) {
                    sieve[j] = false;
                }
            }
        }
    }
    
    bool isPrime(int n) {
        if (n > maxN) {
            throw invalid_argument("Number exceeds sieve range");
        }
        return sieve[n];
    }
    
    vector<int> getPrimesUpTo(int n) {
        vector<int> primes;
        for (int i = 2; i <= min(n, maxN); i++) {
            if (sieve[i]) {
                primes.push_back(i);
            }
        }
        return primes;
    }
};

// Test function with comprehensive test cases
void runTests() {
    Solution sol;
    
    // Test cases covering various scenarios
    vector<int> testCases = {1, 2, 3, 4, 5, 17, 25, 29, 97, 100, 101, 997, 1009};
    
    cout << "=== CHECK FOR PRIME - COMPREHENSIVE TESTING ===\n\n";
    
    for (int n : testCases) {
        cout << "Testing n = " << n << ":\n";
        
        // Test all approaches
        bool result1 = sol.isPrimeBruteForce(n);
        bool result2 = sol.isPrimeOptimized(n);
        bool result3 = sol.isPrimeSkipEven(n);
        bool result4 = sol.isPrime6kOptimization(n);
        bool result5 = sol.isPrimeUsingSTL(n);
        
        cout << "Brute Force: " << (result1 ? "Prime" : "Not Prime") << "\n";
        cout << "Optimized: " << (result2 ? "Prime" : "Not Prime") << "\n";
        cout << "Skip Even: " << (result3 ? "Prime" : "Not Prime") << "\n";
        cout << "6k±1 Optimization: " << (result4 ? "Prime" : "Not Prime") << "\n";
        cout << "Using STL: " << (result5 ? "Prime" : "Not Prime") << "\n";
        
        // Verify all approaches give same result
        if (result1 == result2 && result2 == result3 && result3 == result4 && result4 == result5) {
            cout << "✓ All approaches agree\n";
        } else {
            cout << "✗ Approaches disagree!\n";
        }
        
        cout << "---\n";
    }
    
    // Test Sieve approach
    cout << "\n=== SIEVE OF ERATOSTHENES TESTING ===\n";
    PrimeSieve sieve(1000);
    
    cout << "First 20 primes: ";
    vector<int> primes = sieve.getPrimesUpTo(100);
    for (int i = 0; i < min(20, (int)primes.size()); i++) {
        cout << primes[i] << " ";
    }
    cout << "\n";
    
    // Test some numbers with sieve
    vector<int> sieveTests = {97, 98, 99, 100, 101};
    for (int n : sieveTests) {
        cout << n << " is " << (sieve.isPrime(n) ? "Prime" : "Not Prime") << "\n";
    }
}

// Performance comparison function
void performanceTest() {
    cout << "\n=== PERFORMANCE COMPARISON ===\n";
    Solution sol;
    
    vector<int> largePrimes = {982451653, 982451654, 982451655}; // Large numbers for testing
    vector<int> testNumbers = {97, 101, 997, 1009, 10007}; // Smaller numbers
    
    for (int n : testNumbers) {
        cout << "\nTesting n = " << n << ":\n";
        
        // Time the optimized approach
        auto start = chrono::high_resolution_clock::now();
        bool result = sol.isPrime6kOptimization(n);
        auto end = chrono::high_resolution_clock::now();
        
        auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
        cout << "6k±1 Optimization: " << (result ? "Prime" : "Not Prime");
        cout << " (Time: " << duration.count() << " microseconds)\n";
    }
}

int main() {
    runTests();
    performanceTest();
    
    // Interactive testing
    cout << "\n=== INTERACTIVE TESTING ===\n";
    cout << "Enter a number to check if it's prime (0 to exit): ";
    
    int n;
    Solution sol;
    
    while (cin >> n && n != 0) {
        if (n < 1) {
            cout << "Please enter a positive integer.\n";
            continue;
        }
        
        cout << "\nChecking if " << n << " is prime:\n";
        
        // Use the most optimized approach
        bool isPrime = sol.isPrime6kOptimization(n);
        cout << "Result: " << n << " is " << (isPrime ? "Prime" : "Not Prime") << "\n";
        
        // Show some factors if not prime
        if (!isPrime && n > 1) {
            cout << "Some factors: ";
            for (int i = 2; i * i <= n; i++) {
                if (n % i == 0) {
                    cout << i << " × " << n/i << " ";
                    break;
                }
            }
            cout << "\n";
        }
        
        cout << "\nEnter another number (0 to exit): ";
    }
    
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:

1. OPTIMIZATION PROGRESSION:
   - Brute force: O(n) - check all numbers
   - Basic optimization: O(sqrt(n)) - only check up to sqrt(n)
   - Skip evens: O(sqrt(n)/2) - skip even numbers after 2
   - 6k±1: O(sqrt(n)/3) - only check numbers of form 6k±1

2. MATHEMATICAL INSIGHTS:
   - All primes > 3 are of the form 6k±1
   - This is because numbers of form 6k, 6k+2, 6k+3, 6k+4 are composite
   - Only 6k+1 and 6k+5 (= 6k-1) can be prime

3. EDGE CASES TO HANDLE:
   - n ≤ 1: Not prime by definition
   - n = 2: Only even prime
   - n = 3: Smallest odd prime
   - Even numbers > 2: Always composite

4. WHEN TO USE EACH APPROACH:
   - Single query: Use 6k±1 optimization
   - Multiple queries on same range: Use Sieve of Eratosthenes
   - Very large numbers: Consider probabilistic tests (Miller-Rabin)

5. COMPLEXITY ANALYSIS:
   - Time: O(sqrt(n)) for single query optimized approaches
   - Space: O(1) for single query, O(n) for sieve
   - Sieve preprocessing: O(n log log n)

6. FOLLOW-UP QUESTIONS:
   - How to find next prime after n?
   - How to check primality for very large numbers?
   - How to generate first n prime numbers efficiently?
   - What about probabilistic primality tests?

7. PRACTICAL CONSIDERATIONS:
   - For competitive programming: 6k±1 optimization usually sufficient
   - For cryptography: Need more sophisticated tests for large numbers
   - Memory vs time tradeoff: Sieve uses more memory but faster for multiple queries
*/
