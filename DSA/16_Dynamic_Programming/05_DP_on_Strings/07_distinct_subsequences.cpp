/*
Problem: Distinct Subsequences (DP-32)
Link: https://takeuforward.org/data-structure/distinct-subsequences-dp-32/

Problem Statement:
Given two strings s and t, return the number of distinct subsequences of s which equals t.
The test cases are generated so that the answer fits on a 32-bit signed integer.

Example 1:
Input: s = "rabbbit", t = "rabbit"
Output: 3
Explanation:
As shown below, there are 3 ways you can generate "rabbit" from s.
rabbbit -> rabbit (remove middle 'b')
rabbbit -> rabbit (remove first 'b')  
rabbbit -> rabbit (remove last 'b')

Example 2:
Input: s = "babgbag", t = "bag"
Output: 5
Explanation:
As shown below, there are 5 ways you can generate "bag" from s.
babgbag -> bag
babgbag -> bag
babgbag -> bag
babgbag -> bag
babgbag -> bag

CONCEPT & APPROACH:
This problem asks us to count the number of ways we can form string t as a subsequence of string s.

Key insights:
1. We need to count all possible ways, not just find if it's possible
2. When characters match, we have two choices: use this character or skip it
3. When characters don't match, we can only skip the character from s

Recurrence Relations:
- If s[i] == t[j]: dp[i][j] = dp[i-1][j-1] + dp[i-1][j]
  (use current char + skip current char from s)
- If s[i] != t[j]: dp[i][j] = dp[i-1][j]
  (skip current char from s)

Base cases:
- dp[i][0] = 1 for all i (empty string t can be formed in 1 way)
- dp[0][j] = 0 for j > 0 (non-empty t cannot be formed from empty s)

Time Complexity: O(m*n) where m = len(s), n = len(t)
Space Complexity: O(m*n) for 2D DP, can be optimized to O(n)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Approach 1: 2D DP (Tabulation)
    // Time: O(m*n), Space: O(m*n)
    int numDistinctTabulation(string s, string t) {
        int m = s.length(), n = t.length();
        
        // Use long long to handle potential overflow during computation
        vector<vector<long long>> dp(m + 1, vector<long long>(n + 1, 0));
        
        // Base case: empty string t can be formed in 1 way
        for (int i = 0; i <= m; i++) {
            dp[i][0] = 1;
        }
        
        // Fill the DP table
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (s[i - 1] == t[j - 1]) {
                    // Two choices: use this character or skip it
                    dp[i][j] = dp[i - 1][j - 1] + dp[i - 1][j];
                } else {
                    // Only choice: skip this character from s
                    dp[i][j] = dp[i - 1][j];
                }
            }
        }
        
        return (int)dp[m][n];
    }
    
    // Approach 2: Space Optimized DP
    // Time: O(m*n), Space: O(n)
    int numDistinctOptimized(string s, string t) {
        int m = s.length(), n = t.length();
        
        vector<long long> prev(n + 1, 0), curr(n + 1, 0);
        
        // Base case
        prev[0] = curr[0] = 1;
        
        for (int i = 1; i <= m; i++) {
            curr[0] = 1; // Reset base case for current row
            
            for (int j = 1; j <= n; j++) {
                if (s[i - 1] == t[j - 1]) {
                    curr[j] = prev[j - 1] + prev[j];
                } else {
                    curr[j] = prev[j];
                }
            }
            
            prev = curr;
        }
        
        return (int)prev[n];
    }
    
    // Approach 3: Further Space Optimized (Single Array)
    // Time: O(m*n), Space: O(n)
    int numDistinctSingleArray(string s, string t) {
        int m = s.length(), n = t.length();
        
        vector<long long> dp(n + 1, 0);
        dp[0] = 1; // Base case
        
        for (int i = 1; i <= m; i++) {
            // Process from right to left to avoid overwriting needed values
            for (int j = n; j >= 1; j--) {
                if (s[i - 1] == t[j - 1]) {
                    dp[j] = dp[j - 1] + dp[j];
                }
                // If characters don't match, dp[j] remains the same
            }
        }
        
        return (int)dp[n];
    }
    
    // Approach 4: Recursive with Memoization
    // Time: O(m*n), Space: O(m*n)
    int numDistinctMemo(string s, string t) {
        int m = s.length(), n = t.length();
        vector<vector<long long>> memo(m, vector<long long>(n, -1));
        return (int)solveMemo(s, t, m - 1, n - 1, memo);
    }
    
private:
    long long solveMemo(string& s, string& t, int i, int j, vector<vector<long long>>& memo) {
        // Base cases
        if (j < 0) return 1; // Empty t can be formed in 1 way
        if (i < 0) return 0; // Non-empty t cannot be formed from empty s
        
        if (memo[i][j] != -1) return memo[i][j];
        
        if (s[i] == t[j]) {
            // Two choices: use this character or skip it
            memo[i][j] = solveMemo(s, t, i - 1, j - 1, memo) + solveMemo(s, t, i - 1, j, memo);
        } else {
            // Only choice: skip this character from s
            memo[i][j] = solveMemo(s, t, i - 1, j, memo);
        }
        
        return memo[i][j];
    }

public:
    // Approach 5: Recursive (Brute Force) - for understanding
    // Time: O(2^m), Space: O(m) - recursion stack
    int numDistinctRecursive(string s, string t) {
        return solveRecursive(s, t, s.length() - 1, t.length() - 1);
    }
    
private:
    int solveRecursive(string& s, string& t, int i, int j) {
        // Base cases
        if (j < 0) return 1; // Empty t can be formed in 1 way
        if (i < 0) return 0; // Non-empty t cannot be formed from empty s
        
        if (s[i] == t[j]) {
            // Two choices: use this character or skip it
            return solveRecursive(s, t, i - 1, j - 1) + solveRecursive(s, t, i - 1, j);
        } else {
            // Only choice: skip this character from s
            return solveRecursive(s, t, i - 1, j);
        }
    }

public:
    // Approach 6: Handle edge cases and constraints
    // Time: O(m*n), Space: O(n)
    int numDistinctWithConstraints(string s, string t) {
        int m = s.length(), n = t.length();
        
        // Early termination conditions
        if (n > m) return 0; // t cannot be longer than s
        if (n == 0) return 1; // Empty t
        if (m == 0) return 0; // Empty s but non-empty t
        
        // Check if all characters of t exist in s
        vector<int> freq_s(26, 0), freq_t(26, 0);
        for (char c : s) freq_s[c - 'a']++;
        for (char c : t) freq_t[c - 'a']++;
        
        for (int i = 0; i < 26; i++) {
            if (freq_t[i] > freq_s[i]) return 0;
        }
        
        // Use single array optimization
        return numDistinctSingleArray(s, t);
    }
    
    // Approach 7: Print one valid subsequence formation
    // Time: O(m*n), Space: O(m*n)
    string printOneSubsequence(string s, string t) {
        int m = s.length(), n = t.length();
        vector<vector<long long>> dp(m + 1, vector<long long>(n + 1, 0));
        
        // Build DP table
        for (int i = 0; i <= m; i++) dp[i][0] = 1;
        
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (s[i - 1] == t[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1] + dp[i - 1][j];
                } else {
                    dp[i][j] = dp[i - 1][j];
                }
            }
        }
        
        if (dp[m][n] == 0) return "No valid subsequence";
        
        // Reconstruct one valid subsequence
        string result = "";
        int i = m, j = n;
        
        while (i > 0 && j > 0) {
            if (s[i - 1] == t[j - 1]) {
                // We can either use this character or skip it
                // Let's use it if it contributes to the solution
                if (dp[i - 1][j - 1] > 0) {
                    result = s[i - 1] + result;
                    i--;
                    j--;
                } else {
                    i--; // Skip this character
                }
            } else {
                i--; // Skip this character
            }
        }
        
        return result;
    }
    
    // Approach 8: Count with specific constraints (e.g., case sensitivity)
    // Time: O(m*n), Space: O(n)
    int numDistinctCaseInsensitive(string s, string t) {
        // Convert to lowercase
        transform(s.begin(), s.end(), s.begin(), ::tolower);
        transform(t.begin(), t.end(), t.begin(), ::tolower);
        
        return numDistinctSingleArray(s, t);
    }
};

// Test function
void testDistinctSubsequences() {
    Solution sol;
    
    // Test cases
    vector<pair<string, string>> testCases = {
        {"rabbbit", "rabbit"},     // Expected: 3
        {"babgbag", "bag"},        // Expected: 5
        {"", ""},                  // Expected: 1
        {"abc", ""},               // Expected: 1
        {"", "abc"},               // Expected: 0
        {"abc", "abc"},            // Expected: 1
        {"abc", "def"},            // Expected: 0
        {"aaa", "aa"},             // Expected: 3
        {"aab", "ab"},             // Expected: 2
        {"aaabbbccc", "abc"},      // Expected: 27
        {"abcdef", "ace"},         // Expected: 1
        {"adbdadeecadeadeccaeaabdabdbcdabddddabcaaadbabaaedabaabbaaaaaaababadaaacbdcabcadbeeaabcddcebddebeebedaecccbdcbcedbdaeaedcdebeecdaaedaacadbdccabddaddacdddc", "bcddceeeebecbc"} // Large test case
    };
    
    cout << "=== Distinct Subsequences Test Cases ===\n\n";
    
    for (int i = 0; i < testCases.size(); i++) {
        string s = testCases[i].first;
        string t = testCases[i].second;
        
        cout << "Test Case " << (i + 1) << ": s = \"" << s << "\", t = \"" << t << "\"\n";
        
        // Test all approaches
        int result1 = sol.numDistinctTabulation(s, t);
        int result2 = sol.numDistinctOptimized(s, t);
        int result3 = sol.numDistinctSingleArray(s, t);
        int result4 = sol.numDistinctMemo(s, t);
        int result5 = sol.numDistinctWithConstraints(s, t);
        
        cout << "2D DP: " << result1 << "\n";
        cout << "Space Optimized: " << result2 << "\n";
        cout << "Single Array: " << result3 << "\n";
        cout << "Memoization: " << result4 << "\n";
        cout << "With Constraints: " << result5 << "\n";
        
        // Print one valid subsequence if exists
        string oneSubseq = sol.printOneSubsequence(s, t);
        cout << "One valid formation: " << oneSubseq << "\n";
        
        // Test case insensitive version
        int caseInsensitive = sol.numDistinctCaseInsensitive(s, t);
        cout << "Case insensitive: " << caseInsensitive << "\n";
        
        cout << "---\n";
    }
}

int main() {
    testDistinctSubsequences();
    return 0;
}

/*
COMPLEXITY ANALYSIS:

1. 2D DP (Tabulation):
   - Time: O(m*n) - fill m*n table
   - Space: O(m*n) - DP table
   - Most intuitive approach

2. Space Optimized (Two Arrays):
   - Time: O(m*n) - same computation
   - Space: O(n) - only need previous row
   - Good balance of clarity and efficiency

3. Single Array Optimization:
   - Time: O(m*n) - same computation
   - Space: O(n) - single array, process right to left
   - Most space efficient

4. Memoization:
   - Time: O(m*n) - each state computed once
   - Space: O(m*n) - memo table + recursion stack
   - Top-down approach

5. Recursive (Brute Force):
   - Time: O(2^m) - exponential branching
   - Space: O(m) - recursion stack
   - Only for understanding, not practical

INTERVIEW INSIGHTS:
1. Start with the recurrence relation explanation
2. Explain the two choices when characters match
3. Show base cases clearly
4. Discuss space optimization techniques
5. Handle edge cases (empty strings, impossible cases)
6. Be ready to trace through a small example
7. Mention overflow considerations for large inputs

KEY PATTERNS:
- Counting DP problems
- String matching with choices
- Space optimization using rolling arrays
- Right-to-left processing for single array optimization
- Subsequence vs substring distinction

FOLLOW-UP QUESTIONS:
1. What if we want case-insensitive matching?
2. How to handle very large numbers (modular arithmetic)?
3. What if we want to find all distinct ways (not just count)?
4. How to optimize for very long strings?
5. What if characters have different weights/costs?

EDGE CASES:
- Empty strings (one or both)
- t longer than s (impossible case)
- Identical strings (result = 1)
- No common characters (result = 0)
- All characters same
- Very large inputs (overflow considerations)

COMMON MISTAKES:
1. Forgetting the base case dp[i][0] = 1
2. Wrong indexing in string comparison
3. Not handling overflow for large results
4. Incorrect space optimization direction
5. Missing edge case handling

OPTIMIZATION TECHNIQUES:
1. Early termination if t longer than s
2. Character frequency check before DP
3. Single array with right-to-left processing
4. Using long long to prevent overflow during computation
*/
