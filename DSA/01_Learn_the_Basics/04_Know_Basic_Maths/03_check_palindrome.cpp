#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: Check Palindrome
DIFFICULTY: Easy
TOPIC: Basic Mathematics

PROBLEM STATEMENT:
Given an integer x, return true if x is a palindrome, and false otherwise.
A palindrome number reads the same backward as forward.

APPROACH & INTUITION:
A number is palindrome if it reads the same from left to right and right to left.
Several approaches:
1. Convert to string and check if string is palindrome
2. Reverse the entire number and compare with original
3. Reverse only half the number (most optimal)

The half-reversal approach is most efficient as it avoids potential overflow issues
and processes only half the digits.

ALGORITHM (Half Reversal):
1. Handle edge cases: negative numbers are not palindromes
2. Numbers ending in 0 (except 0 itself) are not palindromes
3. Reverse only the second half of the number
4. Compare first half with reversed second half
5. For odd length numbers, ignore the middle digit

TIME COMPLEXITY: O(log10(n))
SPACE COMPLEXITY: O(1)
REASONING: We process half the digits, so log10(n)/2 operations.
Space is constant as we only use a few variables.

EDGE CASES:
- Negative numbers (not palindromes by definition)
- Single digit numbers (all are palindromes)
- Numbers ending in 0 (except 0 itself, not palindromes)
- Even vs odd length numbers

SIMILAR PROBLEMS:
- Reverse a number
- Valid palindrome string
- Palindrome linked list
*/

// APPROACH 1: HALF REVERSAL (Most Optimal)
class Solution1 {
public:
    bool isPalindrome(int x) {
        // Negative numbers are not palindromes
        // Numbers ending in 0 (except 0 itself) are not palindromes
        if (x < 0 || (x % 10 == 0 && x != 0)) {
            return false;
        }
        
        int reversedHalf = 0;
        
        // Reverse only the second half of the number
        // Continue until x becomes less than or equal to reversedHalf
        while (x > reversedHalf) {
            reversedHalf = reversedHalf * 10 + x % 10;
            x /= 10;
        }
        
        // For even length: x == reversedHalf
        // For odd length: x == reversedHalf / 10 (ignore middle digit)
        return x == reversedHalf || x == reversedHalf / 10;
    }
};

// APPROACH 2: FULL REVERSAL (Simple but potential overflow)
class Solution2 {
public:
    bool isPalindrome(int x) {
        // Negative numbers are not palindromes
        if (x < 0) return false;
        
        // Store original number
        int original = x;
        long long reversed = 0;
        
        // Reverse the entire number
        while (x > 0) {
            reversed = reversed * 10 + x % 10;
            x /= 10;
        }
        
        // Check if reversed number equals original
        return original == reversed;
    }
};

// APPROACH 3: STRING CONVERSION (Simple but uses extra space)
class Solution3 {
public:
    bool isPalindrome(int x) {
        // Negative numbers are not palindromes
        if (x < 0) return false;
        
        string str = to_string(x);
        string reversed = str;
        reverse(reversed.begin(), reversed.end());
        
        return str == reversed;
    }
};

// APPROACH 4: TWO POINTER ON STRING (Alternative string approach)
class Solution4 {
public:
    bool isPalindrome(int x) {
        // Negative numbers are not palindromes
        if (x < 0) return false;
        
        string str = to_string(x);
        int left = 0, right = str.length() - 1;
        
        while (left < right) {
            if (str[left] != str[right]) {
                return false;
            }
            left++;
            right--;
        }
        
        return true;
    }
};

// APPROACH 5: RECURSIVE SOLUTION
class Solution5 {
public:
    bool isPalindrome(int x) {
        if (x < 0) return false;
        if (x < 10) return true;
        
        string str = to_string(x);
        return isPalindromeRecursive(str, 0, str.length() - 1);
    }
    
private:
    bool isPalindromeRecursive(const string& str, int left, int right) {
        // Base case: if pointers meet or cross, it's a palindrome
        if (left >= right) return true;
        
        // If characters don't match, not a palindrome
        if (str[left] != str[right]) return false;
        
        // Recursively check the remaining substring
        return isPalindromeRecursive(str, left + 1, right - 1);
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
        {121, true},        // Odd length palindrome
        {-121, false},      // Negative number
        {10, false},        // Number ending in 0
        {0, true},          // Zero (special case)
        {12321, true},      // Odd length palindrome
        {1221, true},       // Even length palindrome
        {123, false},       // Not a palindrome
        {7, true},          // Single digit
        {1234321, true},    // Longer palindrome
        {1234567, false}    // Longer non-palindrome
    };
    
    cout << "Testing Palindrome Check Solutions:\n";
    cout << "===================================\n";
    
    for (auto& test : testCases) {
        int input = test.first;
        bool expected = test.second;
        
        cout << "Input: " << input << " | Expected: " << (expected ? "true" : "false") << endl;
        
        bool result1 = sol1.isPalindrome(input);
        bool result2 = sol2.isPalindrome(input);
        bool result3 = sol3.isPalindrome(input);
        bool result4 = sol4.isPalindrome(input);
        bool result5 = sol5.isPalindrome(input);
        
        cout << "Half Reversal: " << (result1 ? "true" : "false") << " | ";
        cout << "Full Reversal: " << (result2 ? "true" : "false") << " | ";
        cout << "String: " << (result3 ? "true" : "false") << " | ";
        cout << "Two Pointer: " << (result4 ? "true" : "false") << " | ";
        cout << "Recursive: " << (result5 ? "true" : "false") << endl;
        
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

1. APPROACH SELECTION:
   - Half reversal is most optimal (no overflow risk, O(log n/2) time)
   - Full reversal is intuitive but has overflow risk
   - String approaches are simple but use extra space

2. EDGE CASE HANDLING:
   - Negative numbers: typically not considered palindromes
   - Numbers ending in 0: only 0 itself is palindrome
   - Single digit numbers: all are palindromes
   - Zero: special case that is palindrome

3. COMPLEXITY ANALYSIS:
   - Time: O(log n) for all approaches
   - Space: O(1) for mathematical approaches, O(log n) for string approaches
   - Half reversal processes only half the digits

4. OPTIMIZATION INSIGHTS:
   - Half reversal avoids potential integer overflow
   - Early termination for numbers ending in 0
   - No need to reverse entire number

5. FOLLOW-UP QUESTIONS:
   - "How would you handle this without converting to string?"
   - "What if negative numbers could be palindromes?"
   - "Can you solve this with O(1) space?"
   - "How would you handle very large numbers?"

6. COMMON MISTAKES:
   - Not handling negative numbers properly
   - Forgetting about numbers ending in 0
   - Integer overflow in full reversal approach
   - Not considering the middle digit in odd-length numbers

7. ALTERNATIVE IMPLEMENTATIONS:
   - Digit extraction and comparison
   - Stack-based approach
   - Bit manipulation for binary palindromes

8. REAL-WORLD APPLICATIONS:
   - Data validation
   - Pattern recognition
   - Cryptography applications
   - String processing algorithms
*/
