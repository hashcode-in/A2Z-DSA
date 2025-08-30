#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: Armstrong Numbers
DIFFICULTY: Easy
TOPIC: Basic Mathematics

PROBLEM STATEMENT:
Given an integer n, check whether it is an Armstrong number or not.
An Armstrong number is a number that is equal to the sum of its own digits each raised to the power of the number of digits.

Examples:
- 153 is Armstrong: 1³ + 5³ + 3³ = 1 + 125 + 27 = 153
- 9474 is Armstrong: 9⁴ + 4⁴ + 7⁴ + 4⁴ = 6561 + 256 + 2401 + 256 = 9474

APPROACH & INTUITION:
To check if a number is Armstrong:
1. Count the number of digits
2. Extract each digit and raise it to the power of digit count
3. Sum all the powered digits
4. Compare with original number

Key challenge: Handle large numbers and potential overflow during power calculation.

ALGORITHM:
1. Store original number and count digits
2. Extract digits one by one from right to left
3. Calculate digit^(number of digits) and add to sum
4. Compare final sum with original number

TIME COMPLEXITY: O(d) where d is number of digits
SPACE COMPLEXITY: O(1)
REASONING: We process each digit once, and d = log10(n).
Space is constant as we only use a few variables.

EDGE CASES:
- Single digit numbers (all are Armstrong: 0-9)
- Large numbers causing overflow
- Negative numbers (typically not considered Armstrong)
- Zero

SIMILAR PROBLEMS:
- Perfect numbers
- Narcissistic numbers
- Happy numbers
- Sum of digits problems
*/

// APPROACH 1: STANDARD APPROACH (Most Common)
class Solution1 {
public:
    bool isArmstrong(int n) {
        // Handle negative numbers
        if (n < 0) return false;
        
        int original = n;
        int digitCount = countDigits(n);
        long long sum = 0;
        
        // Extract digits and calculate sum of powers
        while (n > 0) {
            int digit = n % 10;
            sum += power(digit, digitCount);
            n /= 10;
        }
        
        return sum == original;
    }
    
private:
    int countDigits(int n) {
        if (n == 0) return 1;
        int count = 0;
        while (n > 0) {
            count++;
            n /= 10;
        }
        return count;
    }
    
    long long power(int base, int exp) {
        long long result = 1;
        for (int i = 0; i < exp; i++) {
            result *= base;
        }
        return result;
    }
};

// APPROACH 2: USING STL POW FUNCTION
class Solution2 {
public:
    bool isArmstrong(int n) {
        if (n < 0) return false;
        
        int original = n;
        int digitCount = to_string(n).length();
        long long sum = 0;
        
        while (n > 0) {
            int digit = n % 10;
            sum += (long long)pow(digit, digitCount);
            n /= 10;
        }
        
        return sum == original;
    }
};

// APPROACH 3: OPTIMIZED WITH EARLY TERMINATION
class Solution3 {
public:
    bool isArmstrong(int n) {
        if (n < 0) return false;
        if (n < 10) return true;  // Single digits are Armstrong
        
        int original = n;
        int digitCount = countDigits(n);
        long long sum = 0;
        
        while (n > 0) {
            int digit = n % 10;
            long long digitPower = power(digit, digitCount);
            sum += digitPower;
            
            // Early termination if sum exceeds original
            if (sum > original) return false;
            
            n /= 10;
        }
        
        return sum == original;
    }
    
private:
    int countDigits(int n) {
        return to_string(n).length();
    }
    
    long long power(int base, int exp) {
        long long result = 1;
        for (int i = 0; i < exp; i++) {
            result *= base;
            // Prevent overflow
            if (result > INT_MAX) break;
        }
        return result;
    }
};

// APPROACH 4: RECURSIVE SOLUTION
class Solution4 {
public:
    bool isArmstrong(int n) {
        if (n < 0) return false;
        
        int digitCount = countDigits(n);
        return checkArmstrongRecursive(n, n, digitCount);
    }
    
private:
    int countDigits(int n) {
        if (n == 0) return 1;
        if (n < 10) return 1;
        return 1 + countDigits(n / 10);
    }
    
    bool checkArmstrongRecursive(int n, int original, int digitCount) {
        // Base case: no more digits
        if (n == 0) return true;
        
        int digit = n % 10;
        long long digitPower = power(digit, digitCount);
        
        // Check remaining digits
        return checkArmstrongRecursive(n / 10, original - digitPower, digitCount) && 
               (original >= digitPower);
    }
    
    long long power(int base, int exp) {
        if (exp == 0) return 1;
        return base * power(base, exp - 1);
    }
};

// APPROACH 5: USING VECTOR TO STORE DIGITS
class Solution5 {
public:
    bool isArmstrong(int n) {
        if (n < 0) return false;
        
        vector<int> digits = extractDigits(n);
        int digitCount = digits.size();
        long long sum = 0;
        
        for (int digit : digits) {
            sum += power(digit, digitCount);
        }
        
        return sum == n;
    }
    
private:
    vector<int> extractDigits(int n) {
        vector<int> digits;
        if (n == 0) {
            digits.push_back(0);
            return digits;
        }
        
        while (n > 0) {
            digits.push_back(n % 10);
            n /= 10;
        }
        return digits;
    }
    
    long long power(int base, int exp) {
        return (long long)pow(base, exp);
    }
};

// TEST CASES
void runTests() {
    Solution1 sol1;
    Solution2 sol2;
    Solution3 sol3;
    Solution4 sol4;
    Solution5 sol5;
    
    // Test cases with expected outputs
    vector<pair<int, bool>> testCases = {
        {153, true},        // 1³ + 5³ + 3³ = 153
        {9474, true},       // 9⁴ + 4⁴ + 7⁴ + 4⁴ = 9474
        {371, true},        // 3³ + 7³ + 1³ = 371
        {407, true},        // 4³ + 0³ + 7³ = 407
        {123, false},       // Not Armstrong
        {0, true},          // Single digit
        {5, true},          // Single digit
        {1634, true},       // 1⁴ + 6⁴ + 3⁴ + 4⁴ = 1634
        {8208, true},       // 8⁴ + 2⁴ + 0⁴ + 8⁴ = 8208
        {1000, false},      // Not Armstrong
        {-153, false}       // Negative number
    };
    
    cout << "Testing Armstrong Number Solutions:\n";
    cout << "===================================\n";
    
    for (auto& test : testCases) {
        int input = test.first;
        bool expected = test.second;
        
        cout << "Input: " << input << " | Expected: " << (expected ? "true" : "false") << endl;
        
        bool result1 = sol1.isArmstrong(input);
        bool result2 = sol2.isArmstrong(input);
        bool result3 = sol3.isArmstrong(input);
        bool result4 = sol4.isArmstrong(input);
        bool result5 = sol5.isArmstrong(input);
        
        cout << "Standard: " << (result1 ? "true" : "false") << " | ";
        cout << "STL Pow: " << (result2 ? "true" : "false") << " | ";
        cout << "Optimized: " << (result3 ? "true" : "false") << " | ";
        cout << "Recursive: " << (result4 ? "true" : "false") << " | ";
        cout << "Vector: " << (result5 ? "true" : "false") << endl;
        
        // Verify all approaches give same result
        bool allCorrect = (result1 == expected && result2 == expected && 
                          result3 == expected && result4 == expected && result5 == expected);
        cout << "Status: " << (allCorrect ? "✓ PASS" : "✗ FAIL") << "\n\n";
    }
    
    // Additional test: Find all 3-digit Armstrong numbers
    cout << "All 3-digit Armstrong numbers:\n";
    for (int i = 100; i <= 999; i++) {
        if (sol1.isArmstrong(i)) {
            cout << i << " ";
        }
    }
    cout << "\n\n";
}

int main() {
    runTests();
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:

1. ALGORITHM UNDERSTANDING:
   - Clear explanation of Armstrong number definition
   - Step-by-step breakdown of the checking process
   - Handling of different digit counts (3-digit, 4-digit, etc.)

2. EDGE CASE HANDLING:
   - Single digit numbers (0-9 are all Armstrong)
   - Zero as a special case
   - Negative numbers (typically not considered)
   - Large numbers and overflow concerns

3. OPTIMIZATION TECHNIQUES:
   - Early termination when sum exceeds original
   - Efficient power calculation
   - Avoiding unnecessary computations

4. COMPLEXITY ANALYSIS:
   - Time: O(d) where d is number of digits
   - Space: O(1) for most approaches, O(d) for vector approach
   - Power calculation complexity considerations

5. FOLLOW-UP QUESTIONS:
   - "Find all Armstrong numbers in a given range"
   - "What if we need to handle very large numbers?"
   - "How would you optimize for multiple checks?"
   - "Can you generate Armstrong numbers instead of just checking?"

6. MATHEMATICAL INSIGHTS:
   - Armstrong numbers are also called narcissistic numbers
   - There are only finite Armstrong numbers for each digit count
   - Relationship with perfect digital invariant (PDI)

7. IMPLEMENTATION VARIATIONS:
   - Using different power calculation methods
   - String vs mathematical digit extraction
   - Recursive vs iterative approaches
   - Memory vs computation trade-offs

8. REAL-WORLD APPLICATIONS:
   - Number theory research
   - Recreational mathematics
   - Algorithm design patterns
   - Educational programming examples

9. COMMON MISTAKES:
   - Integer overflow in power calculations
   - Incorrect digit counting
   - Not handling single digits properly
   - Using floating-point arithmetic incorrectly
*/
