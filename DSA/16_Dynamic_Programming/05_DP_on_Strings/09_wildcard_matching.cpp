/*
Problem: Wildcard Matching (DP-34)
Link: https://takeuforward.org/data-structure/wildcard-matching-dp-34/

Problem Statement:
Given an input string (s) and a pattern (p), implement wildcard pattern matching with support for '?' and '*' where:
- '?' Matches any single character.
- '*' Matches any sequence of characters (including the empty sequence).

The matching should cover the entire input string (not partial).

Example 1:
Input: s = "aa", p = "a"
Output: false
Explanation: "a" does not match the entire string "aa".

Example 2:
Input: s = "aa", p = "*"
Output: true
Explanation: '*' matches any sequence.

Example 3:
Input: s = "cb", p = "?a"
Output: false
Explanation: '?' matches 'c', but the second letter is 'a', which does not match 'b'.

CONCEPT & APPROACH:
This is a classic pattern matching problem using dynamic programming.
dp[i][j] represents whether s[0...i-1] matches p[0...j-1].

Key insights:
1. '?' matches exactly one character
2. '*' can match zero or more characters
3. We need to handle all possible matches for '*'

Recurrence Relations:
- If p[j-1] == s[i-1] or p[j-1] == '?': dp[i][j] = dp[i-1][j-1]
- If p[j-1] == '*': dp[i][j] = dp[i-1][j] || dp[i][j-1] || dp[i-1][j-1]
  - dp[i-1][j]: '*' matches current character in s
  - dp[i][j-1]: '*' matches empty sequence
  - dp[i-1][j-1]: '*' matches current character and we're done with it
- Else: dp[i][j] = false

Base cases:
- dp[0][0] = true (empty string matches empty pattern)
- dp[i][0] = false for i > 0 (non-empty string can't match empty pattern)
- dp[0][j] = dp[0][j-1] if p[j-1] == '*' (handle leading stars)

Time Complexity: O(m*n) where m = len(s), n = len(p)
Space Complexity: O(m*n) for 2D DP, can be optimized to O(n)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Approach 1: 2D DP (Tabulation)
    // Time: O(m*n), Space: O(m*n)
    bool isMatchTabulation(string s, string p) {
        int m = s.length(), n = p.length();
        vector<vector<bool>> dp(m + 1, vector<bool>(n + 1, false));
        
        // Base case: empty string matches empty pattern
        dp[0][0] = true;
        
        // Handle patterns with leading '*'
        for (int j = 1; j <= n; j++) {
            if (p[j - 1] == '*') {
                dp[0][j] = dp[0][j - 1];
            }
        }
        
        // Fill the DP table
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (p[j - 1] == '*') {
                    // '*' can match empty, one, or more characters
                    dp[i][j] = dp[i][j - 1] ||     // Match empty
                              dp[i - 1][j] ||      // Match one or more
                              dp[i - 1][j - 1];    // Match exactly one
                } else if (p[j - 1] == '?' || p[j - 1] == s[i - 1]) {
                    // '?' matches any character, or exact character match
                    dp[i][j] = dp[i - 1][j - 1];
                }
                // If none of above, dp[i][j] remains false
            }
        }
        
        return dp[m][n];
    }
    
    // Approach 2: Space Optimized DP
    // Time: O(m*n), Space: O(n)
    bool isMatchOptimized(string s, string p) {
        int m = s.length(), n = p.length();
        vector<bool> prev(n + 1, false), curr(n + 1, false);
        
        // Base case
        prev[0] = true;
        
        // Handle patterns with leading '*'
        for (int j = 1; j <= n; j++) {
            if (p[j - 1] == '*') {
                prev[j] = prev[j - 1];
            }
        }
        
        for (int i = 1; i <= m; i++) {
            curr[0] = false; // Non-empty string can't match empty pattern
            
            for (int j = 1; j <= n; j++) {
                if (p[j - 1] == '*') {
                    curr[j] = curr[j - 1] || prev[j] || prev[j - 1];
                } else if (p[j - 1] == '?' || p[j - 1] == s[i - 1]) {
                    curr[j] = prev[j - 1];
                } else {
                    curr[j] = false;
                }
            }
            
            prev = curr;
        }
        
        return prev[n];
    }
    
    // Approach 3: Recursive with Memoization
    // Time: O(m*n), Space: O(m*n)
    bool isMatchMemo(string s, string p) {
        int m = s.length(), n = p.length();
        vector<vector<int>> memo(m, vector<int>(n, -1));
        return solveMemo(s, p, m - 1, n - 1, memo);
    }
    
private:
    bool solveMemo(string& s, string& p, int i, int j, vector<vector<int>>& memo) {
        // Base cases
        if (j < 0) return i < 0; // Pattern exhausted
        if (i < 0) {
            // String exhausted, check if remaining pattern is all '*'
            for (int k = 0; k <= j; k++) {
                if (p[k] != '*') return false;
            }
            return true;
        }
        
        if (memo[i][j] != -1) return memo[i][j];
        
        bool result = false;
        
        if (p[j] == '*') {
            // '*' can match empty, one, or more characters
            result = solveMemo(s, p, i, j - 1, memo) ||      // Match empty
                    solveMemo(s, p, i - 1, j, memo) ||       // Match one or more
                    solveMemo(s, p, i - 1, j - 1, memo);     // Match exactly one
        } else if (p[j] == '?' || p[j] == s[i]) {
            result = solveMemo(s, p, i - 1, j - 1, memo);
        }
        
        memo[i][j] = result;
        return result;
    }

public:
    // Approach 4: Iterative approach with two pointers
    // Time: O(m*n) worst case, O(m+n) average case, Space: O(1)
    bool isMatchIterative(string s, string p) {
        int m = s.length(), n = p.length();
        int i = 0, j = 0;
        int starIdx = -1, match = 0;
        
        while (i < m) {
            // If characters match or pattern has '?'
            if (j < n && (p[j] == '?' || s[i] == p[j])) {
                i++;
                j++;
            }
            // If pattern has '*'
            else if (j < n && p[j] == '*') {
                starIdx = j;    // Remember '*' position
                match = i;      // Remember current position in string
                j++;
            }
            // If no match and we have seen '*' before
            else if (starIdx != -1) {
                j = starIdx + 1;  // Go back to position after '*'
                match++;          // Try matching '*' with one more character
                i = match;
            }
            // No match and no '*' to fall back on
            else {
                return false;
            }
        }
        
        // Skip any remaining '*' in pattern
        while (j < n && p[j] == '*') {
            j++;
        }
        
        return j == n;
    }
    
    // Approach 5: Preprocessing pattern to remove consecutive '*'
    // Time: O(m*n), Space: O(n)
    bool isMatchPreprocessed(string s, string p) {
        // Remove consecutive '*' from pattern
        string processedPattern = "";
        for (int i = 0; i < p.length(); i++) {
            if (p[i] != '*' || processedPattern.empty() || processedPattern.back() != '*') {
                processedPattern += p[i];
            }
        }
        
        return isMatchOptimized(s, processedPattern);
    }
    
    // Approach 6: Handle edge cases explicitly
    // Time: O(m*n), Space: O(n)
    bool isMatchWithEdgeCases(string s, string p) {
        // Edge cases
        if (p.empty()) return s.empty();
        if (s.empty()) {
            for (char c : p) {
                if (c != '*') return false;
            }
            return true;
        }
        
        // Remove consecutive '*'
        string cleanPattern = "";
        for (int i = 0; i < p.length(); i++) {
            if (p[i] != '*' || cleanPattern.empty() || cleanPattern.back() != '*') {
                cleanPattern += p[i];
            }
        }
        
        return isMatchOptimized(s, cleanPattern);
    }
    
    // Approach 7: Count-based optimization for simple patterns
    // Time: O(m+n), Space: O(1)
    bool isMatchSimpleOptimization(string s, string p) {
        // Quick check for simple patterns
        if (p == "*") return true;
        if (p.find('*') == string::npos && p.find('?') == string::npos) {
            return s == p;
        }
        
        // Count non-wildcard characters
        int nonWildcards = 0;
        bool hasStar = false;
        
        for (char c : p) {
            if (c == '*') {
                hasStar = true;
            } else if (c != '?') {
                nonWildcards++;
            }
        }
        
        // If no '*' and lengths don't match
        if (!hasStar && s.length() != p.length()) {
            return false;
        }
        
        // If '*' exists but string is too short for non-wildcard chars
        if (hasStar && s.length() < nonWildcards) {
            return false;
        }
        
        // Fall back to full DP solution
        return isMatchOptimized(s, p);
    }
    
    // Approach 8: Recursive (Brute Force) - for understanding
    // Time: O(2^(m+n)), Space: O(m+n)
    bool isMatchRecursive(string s, string p) {
        return solveRecursive(s, p, 0, 0);
    }
    
private:
    bool solveRecursive(string& s, string& p, int i, int j) {
        // Base cases
        if (j == p.length()) return i == s.length();
        if (i == s.length()) {
            // Check if remaining pattern is all '*'
            for (int k = j; k < p.length(); k++) {
                if (p[k] != '*') return false;
            }
            return true;
        }
        
        if (p[j] == '*') {
            // Try all possibilities for '*'
            return solveRecursive(s, p, i, j + 1) ||      // Match empty
                   solveRecursive(s, p, i + 1, j) ||      // Match one or more
                   solveRecursive(s, p, i + 1, j + 1);    // Match exactly one
        } else if (p[j] == '?' || p[j] == s[i]) {
            return solveRecursive(s, p, i + 1, j + 1);
        } else {
            return false;
        }
    }
};

// Test function
void testWildcardMatching() {
    Solution sol;
    
    // Test cases
    vector<pair<string, string>> testCases = {
        {"aa", "a"},           // Expected: false
        {"aa", "*"},           // Expected: true
        {"cb", "?a"},          // Expected: false
        {"adceb", "*a*b*"},    // Expected: true
        {"acdcb", "a*c?b"},    // Expected: false
        {"", ""},              // Expected: true
        {"", "*"},             // Expected: true
        {"", "?"},             // Expected: false
        {"abc", "abc"},        // Expected: true
        {"abc", "a?c"},        // Expected: true
        {"abc", "a*c"},        // Expected: true
        {"abcdef", "a*f"},     // Expected: true
        {"abcdef", "a*g"},     // Expected: false
        {"ho", "ho**"},        // Expected: true
        {"mississippi", "m??*ss*?i*pi"}, // Expected: false
        {"abcabczzzde", "*abc???de*"} // Expected: true
    };
    
    cout << "=== Wildcard Matching Test Cases ===\n\n";
    
    for (int i = 0; i < testCases.size(); i++) {
        string s = testCases[i].first;
        string p = testCases[i].second;
        
        cout << "Test Case " << (i + 1) << ": s = \"" << s << "\", p = \"" << p << "\"\n";
        
        // Test all approaches
        bool result1 = sol.isMatchTabulation(s, p);
        bool result2 = sol.isMatchOptimized(s, p);
        bool result3 = sol.isMatchMemo(s, p);
        bool result4 = sol.isMatchIterative(s, p);
        bool result5 = sol.isMatchPreprocessed(s, p);
        bool result6 = sol.isMatchWithEdgeCases(s, p);
        bool result7 = sol.isMatchSimpleOptimization(s, p);
        
        cout << "2D DP: " << (result1 ? "true" : "false") << "\n";
        cout << "Space Optimized: " << (result2 ? "true" : "false") << "\n";
        cout << "Memoization: " << (result3 ? "true" : "false") << "\n";
        cout << "Iterative: " << (result4 ? "true" : "false") << "\n";
        cout << "Preprocessed: " << (result5 ? "true" : "false") << "\n";
        cout << "With Edge Cases: " << (result6 ? "true" : "false") << "\n";
        cout << "Simple Optimization: " << (result7 ? "true" : "false") << "\n";
        
        // Verify all approaches give same result
        bool allSame = (result1 == result2) && (result2 == result3) && 
                      (result3 == result4) && (result4 == result5) && 
                      (result5 == result6) && (result6 == result7);
        
        cout << "All approaches consistent: " << (allSame ? "Yes" : "No") << "\n";
        
        cout << "---\n";
    }
}

int main() {
    testWildcardMatching();
    return 0;
}

/*
COMPLEXITY ANALYSIS:

1. 2D DP (Tabulation):
   - Time: O(m*n) - fill m*n table
   - Space: O(m*n) - DP table
   - Most intuitive and reliable

2. Space Optimized:
   - Time: O(m*n) - same computation
   - Space: O(n) - only need previous row
   - Best space complexity for DP approach

3. Memoization:
   - Time: O(m*n) - each state computed once
   - Space: O(m*n) - memo table + recursion stack
   - Top-down approach

4. Iterative (Two Pointers):
   - Time: O(m*n) worst case, O(m+n) average
   - Space: O(1) - constant space
   - Most space efficient, good for simple patterns

5. Recursive (Brute Force):
   - Time: O(2^(m+n)) - exponential branching
   - Space: O(m+n) - recursion stack
   - Only for understanding, not practical

INTERVIEW INSIGHTS:
1. Start with understanding '*' and '?' behavior
2. Explain the three choices for '*' (empty, one, multiple)
3. Show base cases clearly
4. Discuss space optimization techniques
5. Mention iterative approach for space efficiency
6. Handle edge cases (empty strings, all stars)
7. Consider preprocessing to remove consecutive '*'

KEY PATTERNS:
- Pattern matching with wildcards
- Multiple choices in DP transitions
- String processing with special characters
- Space optimization using rolling arrays
- Iterative solutions with backtracking

FOLLOW-UP QUESTIONS:
1. What if we have more wildcard characters?
2. How to handle case-insensitive matching?
3. What if we want to find all matching positions?
4. How to optimize for patterns with many consecutive '*'?
5. What if we want to return the matched subsequence?

EDGE CASES:
- Empty string and/or pattern
- Pattern with only '*'
- Pattern with only '?'
- No wildcards in pattern
- String shorter than non-wildcard characters
- Consecutive '*' in pattern

RELATED PROBLEMS:
- Regular Expression Matching (with '.' and '*')
- String matching algorithms
- Pattern matching in text processing
- Glob pattern matching in file systems

COMMON MISTAKES:
1. Not handling '*' matching empty sequence
2. Incorrect base case for empty string/pattern
3. Not preprocessing consecutive '*'
4. Wrong order of conditions in DP transition
5. Forgetting to handle remaining '*' at end

OPTIMIZATION TECHNIQUES:
1. Preprocessing to remove consecutive '*'
2. Early termination for simple patterns
3. Character count validation before DP
4. Iterative approach for space efficiency
5. Memoization for recursive solutions

PRACTICAL APPLICATIONS:
- File system glob patterns
- Command line wildcards
- Text search with wildcards
- Configuration file matching
- URL pattern matching
*/
