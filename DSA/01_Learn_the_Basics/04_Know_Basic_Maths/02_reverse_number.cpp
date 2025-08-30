#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: Reverse a Number
DIFFICULTY: Easy
TOPIC: Basic Mathematics

PROBLEM STATEMENT:
Given a signed 32-bit integer x, return x with its digits reversed. 
If reversing x causes the value to go outside the signed 32-bit integer range [-2^31, 2^31 - 1], 
then return 0.

APPROACH & INTUITION:
To reverse a number, we need to extract digits from right to left and build the result from left to right.
We can do this by:
1. Extract the last digit using modulo operation (n % 10)
2. Add this digit to our result (result = result * 10 + digit)
3. Remove the last digit from original number (n = n / 10)
4. Repeat until n becomes 0

Key challenge: Handle integer overflow during the reversal process.

ALGORITHM:
1. Handle edge cases (0, single digit)
2. Store sign separately and work with absolute value
3. Extract digits one by one from right to left
4. Build reversed number while checking for overflow
5. Apply original sign to result

TIME COMPLEXITY: O(log10(n))
SPACE COMPLEXITY: O(1)
REASONING: We process each digit once, and there are log10(n) digits.
Space is constant as we only use a few variables.

EDGE CASES:
- n = 0 (return 0)
- Single digit numbers
- Negative numbers
- Numbers with trailing zeros (120 -> 21)
- Integer overflow cases

SIMILAR PROBLEMS:
- Check if number is palindrome
- Count digits
- Sum of digits
*/

// APPROACH 1: ITERATIVE WITH OVERFLOW CHECK (Interview Standard)
class Solution1 {
public:
    int reverse(int x) {
        int result = 0;
        
        while (x != 0) {
            int digit = x % 10;  // Extract last digit
            x /= 10;             // Remove last digit
            
            // Check for overflow before multiplying by 10
            // INT_MAX = 2147483647, INT_MIN = -2147483648
            if (result > INT_MAX / 10 || (result == INT_MAX / 10 && digit > 7)) {
                return 0;  // Positive overflow
            }
            if (result < INT_MIN / 10 || (result == INT_MIN / 10 && digit < -8)) {
                return 0;  // Negative overflow
            }
            
            result = result * 10 + digit;
        }
        
        return result;
    }
};

// APPROACH 2: USING LONG LONG TO HANDLE OVERFLOW (Simpler Logic)
class Solution2 {
public:
    int reverse(int x) {
        long long result = 0;
        
        while (x != 0) {
            int digit = x % 10;
            x /= 10;
            result = result * 10 + digit;
        }
        
        // Check if result is within 32-bit integer range
        if (result > INT_MAX || result < INT_MIN) {
            return 0;
        }
        
        return (int)result;
    }
};

// APPROACH 3: STRING BASED APPROACH (Less Preferred)
class Solution3 {
public:
    int reverse(int x) {
        bool isNegative = x < 0;
        string str = to_string(abs(x));
        
        // Reverse the string
        std::reverse(str.begin(), str.end());
        
        try {
            long long result = stoll(str);
            if (isNegative) result = -result;
            
            // Check overflow
            if (result > INT_MAX || result < INT_MIN) {
                return 0;
            }
            
            return (int)result;
        } catch (const std::exception& e) {
            return 0;  // Handle conversion errors
        }
    }
};

// APPROACH 4: RECURSIVE SOLUTION
class Solution4 {
public:
    int reverse(int x) {
        long long result = 0;
        reverseHelper(x, result);
        
        // Check overflow
        if (result > INT_MAX || result < INT_MIN) {
            return 0;
        }
        
        return (int)result;
    }
    
private:
    void reverseHelper(int x, long long& result) {
        if (x == 0) return;
        
        int digit = x % 10;
        result = result * 10 + digit;
        reverseHelper(x / 10, result);
    }
};

// TEST CASES
void runTests() {
    Solution1 sol1;
    Solution2 sol2;
    Solution3 sol3;
    Solution4 sol4;
    
    // Test cases with expected outputs
    vector<pair<int, int>> testCases = {
        {123, 321},         // Normal positive number
        {-123, -321},       // Negative number
        {120, 21},          // Number with trailing zeros
        {0, 0},             // Edge case: zero
        {7, 7},             // Single digit
        {1534236469, 0},    // Overflow case (reversed would be > INT_MAX)
        {-2147483648, 0},   // INT_MIN case
        {1463847412, 2147483641},  // Large number within range
        {-1463847412, -2147483641} // Large negative number
    };
    
    cout << "Testing Reverse Number Solutions:\n";
    cout << "=================================\n";
    
    for (auto& test : testCases) {
        int input = test.first;
        int expected = test.second;
        
        cout << "Input: " << input << " | Expected: " << expected << endl;
        
        int result1 = sol1.reverse(input);
        int result2 = sol2.reverse(input);
        int result3 = sol3.reverse(input);
        int result4 = sol4.reverse(input);
        
        cout << "Iterative: " << result1 << " | ";
        cout << "Long Long: " << result2 << " | ";
        cout << "String: " << result3 << " | ";
        cout << "Recursive: " << result4 << endl;
        
        // Verify all approaches give same result
        bool allCorrect = (result1 == expected && result2 == expected && 
                          result3 == expected && result4 == expected);
        cout << "Status: " << (allCorrect ? "✓ PASS" : "✗ FAIL") << "\n\n";
    }
}

int main() {
    runTests();
    return 0;
}

/*
INTERVIEW DISCUSSION POINTS:

1. OVERFLOW HANDLING:
   - Most critical aspect of this problem
   - INT_MAX = 2,147,483,647 and INT_MIN = -2,147,483,648
   - Need to check before multiplying by 10, not after
   - Two approaches: check before overflow or use larger data type

2. EDGE CASES TO DISCUSS:
   - What happens with trailing zeros? (120 -> 21)
   - How to handle negative numbers?
   - Single digit numbers
   - Zero as input

3. COMPLEXITY ANALYSIS:
   - Time: O(log n) where n is the input number
   - Space: O(1) for iterative approaches
   - Each digit is processed exactly once

4. ALTERNATIVE APPROACHES:
   - String reversal (easier but less efficient)
   - Using long long (simpler overflow check)
   - Mathematical approach (most efficient)

5. FOLLOW-UP QUESTIONS:
   - "What if we couldn't use long long?"
   - "How would you handle this for 64-bit integers?"
   - "Can you do this without extracting individual digits?"

6. COMMON MISTAKES:
   - Not handling overflow properly
   - Forgetting about negative numbers
   - Not considering trailing zeros in original number
   - Checking overflow after multiplication (too late)

7. OPTIMIZATION NOTES:
   - Approach 1 is most memory efficient
   - Approach 2 is easier to understand and implement
   - String approach is least efficient but most readable
*/
