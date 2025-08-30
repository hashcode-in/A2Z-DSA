#include <bits/stdc++.h>
using namespace std;

/*
PROBLEM: Count Digits
DIFFICULTY: Easy
TOPIC: Basic Mathematics

PROBLEM STATEMENT:
Given an integer N, write a program to count the number of digits in N.

APPROACH & INTUITION:
We need to count how many digits are present in a given number.
There are multiple ways to solve this:
1. Convert to string and find length
2. Keep dividing by 10 until number becomes 0
3. Use logarithmic approach: floor(log10(n)) + 1

The division approach is most intuitive and commonly used in interviews.

ALGORITHM:
1. Handle edge case: if n = 0, return 1
2. Handle negative numbers by taking absolute value
3. Keep dividing n by 10 and increment counter
4. Continue until n becomes 0
5. Return the counter

TIME COMPLEXITY: O(log10(n))
SPACE COMPLEXITY: O(1)
REASONING: We divide the number by 10 in each iteration, so we have log10(n) iterations.
Space is constant as we only use a few variables.

EDGE CASES:
- n = 0 (should return 1)
- Negative numbers (count digits in absolute value)
- Single digit numbers
- Large numbers

SIMILAR PROBLEMS:
- Reverse a number
- Check if number is palindrome
- Sum of digits
*/

// APPROACH 1: ITERATIVE DIVISION (Most Common in Interviews)
class Solution1 {
public:
    int countDigits(int n) {
        // Handle edge case: 0 has 1 digit
        if (n == 0) return 1;
        
        // Handle negative numbers by taking absolute value
        n = abs(n);
        
        int count = 0;
        
        // Keep dividing by 10 until number becomes 0
        while (n > 0) {
            count++;        // Increment digit count
            n = n / 10;     // Remove the last digit
        }
        
        return count;
    }
};

// APPROACH 2: STRING CONVERSION (Simple but less preferred in interviews)
class Solution2 {
public:
    int countDigits(int n) {
        // Convert to string and return length
        // Handle negative by taking absolute value first
        string str = to_string(abs(n));
        return str.length();
    }
};

// APPROACH 3: LOGARITHMIC APPROACH (Most Efficient)
class Solution3 {
public:
    int countDigits(int n) {
        // Handle edge case: 0 has 1 digit
        if (n == 0) return 1;
        
        // Handle negative numbers
        n = abs(n);
        
        // Use logarithm: number of digits = floor(log10(n)) + 1
        return floor(log10(n)) + 1;
    }
};

// APPROACH 4: RECURSIVE SOLUTION
class Solution4 {
public:
    int countDigits(int n) {
        // Handle edge case and negative numbers
        if (n == 0) return 1;
        n = abs(n);
        
        return countDigitsRecursive(n);
    }
    
private:
    int countDigitsRecursive(int n) {
        // Base case: if n becomes 0, no more digits
        if (n == 0) return 0;
        
        // Recursive case: count 1 digit + count remaining digits
        return 1 + countDigitsRecursive(n / 10);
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
        {12345, 5},     // Normal positive number
        {0, 1},         // Edge case: zero
        {7, 1},         // Single digit
        {-123, 3},      // Negative number
        {1000, 4},      // Number with trailing zeros
        {999999, 6},    // Large number
        {-1, 1}         // Negative single digit
    };
    
    cout << "Testing Count Digits Solutions:\n";
    cout << "================================\n";
    
    for (auto& test : testCases) {
        int input = test.first;
        int expected = test.second;
        
        cout << "Input: " << input << " | Expected: " << expected << endl;
        
        int result1 = sol1.countDigits(input);
        int result2 = sol2.countDigits(input);
        int result3 = sol3.countDigits(input);
        int result4 = sol4.countDigits(input);
        
        cout << "Iterative: " << result1 << " | ";
        cout << "String: " << result2 << " | ";
        cout << "Logarithmic: " << result3 << " | ";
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

1. APPROACH SELECTION:
   - Iterative division is most commonly expected
   - Shows understanding of basic math operations
   - Easy to trace through with examples

2. EDGE CASE HANDLING:
   - Always ask about negative numbers
   - Clarify if 0 should return 1 or 0
   - Consider integer overflow for very large numbers

3. COMPLEXITY ANALYSIS:
   - Time: O(log n) because we divide by 10 each time
   - Space: O(1) for iterative, O(log n) for recursive due to call stack

4. FOLLOW-UP QUESTIONS:
   - "How would you handle very large numbers that don't fit in int?"
   - "Can you solve this without converting to string?"
   - "What if we need to count digits in different bases?"

5. OPTIMIZATION NOTES:
   - Logarithmic approach is fastest but may have precision issues
   - String approach is simplest but uses extra space
   - Recursive approach shows recursion understanding but uses stack space
*/
