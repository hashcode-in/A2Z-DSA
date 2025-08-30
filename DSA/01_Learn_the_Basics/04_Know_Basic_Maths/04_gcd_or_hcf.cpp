#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: GCD or HCF
DIFFICULTY: Easy
TOPIC: Basic Mathematics

PROBLEM STATEMENT:
Given two integers a and b, find their Greatest Common Divisor (GCD) or Highest Common Factor (HCF).
The GCD of two numbers is the largest positive integer that divides both numbers without a remainder.

APPROACH & INTUITION:
Several approaches to find GCD:
1. Euclidean Algorithm (most efficient) - based on gcd(a,b) = gcd(b, a%b)
2. Brute Force - check all numbers from min(a,b) down to 1
3. Prime Factorization - find common prime factors
4. Subtraction method - keep subtracting smaller from larger

Euclidean algorithm is most efficient and widely used.

ALGORITHM (Euclidean):
1. If b = 0, return a
2. Otherwise, return gcd(b, a % b)
3. Repeat until b becomes 0

TIME COMPLEXITY: O(log(min(a,b)))
SPACE COMPLEXITY: O(1) for iterative, O(log(min(a,b))) for recursive
REASONING: Each step reduces the problem size by at least half.
The number of steps is logarithmic in the smaller number.

EDGE CASES:
- One or both numbers are 0
- Negative numbers
- Same numbers (gcd(a,a) = a)
- One number is 1 (gcd is always 1)
- Prime numbers

SIMILAR PROBLEMS:
- LCM calculation
- Simplifying fractions
- Modular arithmetic
- Extended Euclidean algorithm
*/

// APPROACH 1: EUCLIDEAN ALGORITHM - RECURSIVE (Most Common)
class Solution1 {
public:
    int gcd(int a, int b) {
        // Handle negative numbers by taking absolute values
        a = abs(a);
        b = abs(b);
        
        // Base case: if b is 0, gcd is a
        if (b == 0) return a;
        
        // Recursive case: gcd(a,b) = gcd(b, a%b)
        return gcd(b, a % b);
    }
};

// APPROACH 2: EUCLIDEAN ALGORITHM - ITERATIVE (Space Efficient)
class Solution2 {
public:
    int gcd(int a, int b) {
        // Handle negative numbers
        a = abs(a);
        b = abs(b);
        
        // Iterative implementation
        while (b != 0) {
            int temp = b;
            b = a % b;
            a = temp;
        }
        
        return a;
    }
};

// APPROACH 3: BRUTE FORCE (Less Efficient but Intuitive)
class Solution3 {
public:
    int gcd(int a, int b) {
        a = abs(a);
        b = abs(b);
        
        // Handle edge case
        if (a == 0) return b;
        if (b == 0) return a;
        
        int result = 1;
        int minVal = min(a, b);
        
        // Check all numbers from minVal down to 1
        for (int i = minVal; i >= 1; i--) {
            if (a % i == 0 && b % i == 0) {
                result = i;
                break;  // First (largest) common divisor found
            }
        }
        
        return result;
    }
};

// APPROACH 4: USING STL __gcd FUNCTION
class Solution4 {
public:
    int gcd(int a, int b) {
        a = abs(a);
        b = abs(b);
        
        // Use built-in GCD function
        return __gcd(a, b);
    }
};

// APPROACH 5: SUBTRACTION METHOD (Educational)
class Solution5 {
public:
    int gcd(int a, int b) {
        a = abs(a);
        b = abs(b);
        
        // Keep subtracting smaller from larger until they become equal
        while (a != b) {
            if (a > b) {
                a = a - b;
            } else {
                b = b - a;
            }
        }
        
        return a;  // Both are equal now
    }
};

// BONUS: LCM CALCULATION USING GCD
class LCMSolution {
public:
    int gcd(int a, int b) {
        a = abs(a);
        b = abs(b);
        if (b == 0) return a;
        return gcd(b, a % b);
    }
    
    long long lcm(int a, int b) {
        // LCM(a,b) = (a * b) / GCD(a,b)
        // Use long long to avoid overflow
        return ((long long)abs(a) * abs(b)) / gcd(a, b);
    }
};

// TEST CASES
void runTests() {
    Solution1 sol1;
    Solution2 sol2;
    Solution3 sol3;
    Solution4 sol4;
    Solution5 sol5;
    LCMSolution lcmSol;
    
    // Test cases with expected outputs
    vector<tuple<int, int, int>> testCases = {
        {48, 18, 6},        // Normal case
        {100, 25, 25},      // One divides other
        {17, 13, 1},        // Coprime numbers
        {0, 5, 5},          // One number is 0
        {7, 7, 7},          // Same numbers
        {-12, 8, 4},        // Negative numbers
        {1, 100, 1},        // One number is 1
        {56, 98, 14},       // Larger numbers
        {1071, 462, 21}     // Complex case
    };
    
    cout << "Testing GCD Solutions:\n";
    cout << "======================\n";
    
    for (auto& test : testCases) {
        int a = get<0>(test);
        int b = get<1>(test);
        int expected = get<2>(test);
        
        cout << "GCD(" << a << ", " << b << ") | Expected: " << expected << endl;
        
        int result1 = sol1.gcd(a, b);
        int result2 = sol2.gcd(a, b);
        int result3 = sol3.gcd(a, b);
        int result4 = sol4.gcd(a, b);
        int result5 = sol5.gcd(a, b);
        
        cout << "Recursive: " << result1 << " | ";
        cout << "Iterative: " << result2 << " | ";
        cout << "Brute Force: " << result3 << " | ";
        cout << "STL: " << result4 << " | ";
        cout << "Subtraction: " << result5 << endl;
        
        // Calculate LCM as well
        long long lcmResult = lcmSol.lcm(a, b);
        cout << "LCM(" << a << ", " << b << ") = " << lcmResult << endl;
        
        // Verify all approaches give same result
        bool allCorrect = (result1 == expected && result2 == expected && 
                          result3 == expected && result4 == expected && result5 == expected);
        cout << "Status: " << (allCorrect ? "✓ PASS" : "✗ FAIL") << "\n\n";
    }
}

int main() {
    runTests();
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:

1. ALGORITHM CHOICE:
   - Euclidean algorithm is optimal and most commonly expected
   - Shows understanding of mathematical properties
   - Recursive vs iterative trade-offs (space vs readability)

2. MATHEMATICAL PROPERTIES:
   - gcd(a, 0) = a
   - gcd(a, b) = gcd(b, a % b)
   - gcd(a, b) * lcm(a, b) = a * b
   - gcd is commutative: gcd(a, b) = gcd(b, a)

3. EDGE CASE HANDLING:
   - Zero values: gcd(a, 0) = a
   - Negative numbers: work with absolute values
   - Same numbers: gcd(a, a) = a
   - Coprime numbers: gcd = 1

4. COMPLEXITY ANALYSIS:
   - Euclidean: O(log min(a,b)) time, very efficient
   - Brute force: O(min(a,b)) time, less efficient
   - Subtraction: O(max(a,b)) time in worst case

5. FOLLOW-UP QUESTIONS:
   - "How would you find GCD of multiple numbers?"
   - "Can you implement extended Euclidean algorithm?"
   - "How is GCD used in cryptography?"
   - "What's the relationship between GCD and LCM?"

6. APPLICATIONS:
   - Simplifying fractions: a/b = (a/gcd)/(b/gcd)
   - Cryptography: RSA algorithm uses GCD
   - Computer graphics: pixel calculations
   - Music theory: rhythm and beat calculations

7. OPTIMIZATIONS:
   - For multiple GCD calculations, consider preprocessing
   - Binary GCD algorithm for better performance with large numbers
   - Parallel algorithms for very large numbers

8. COMMON MISTAKES:
   - Not handling negative numbers
   - Forgetting zero cases
   - Integer overflow in LCM calculation
   - Inefficient brute force when Euclidean is expected
*/
