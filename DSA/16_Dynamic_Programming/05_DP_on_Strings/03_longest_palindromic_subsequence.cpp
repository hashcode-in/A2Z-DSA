/*
Problem: Longest Palindromic Subsequence (DP-28)
Link: https://takeuforward.org/data-structure/longest-palindromic-subsequence-dp-28/

Problem Statement:
Given a string s, find the length of the longest palindromic subsequence in it.
A subsequence is a sequence that can be derived from another sequence by deleting 
some or no elements without changing the order of the remaining elements.

Example 1:
Input: s = "bbbab"
Output: 4
Explanation: One possible longest palindromic subsequence is "bbbb".

Example 2:
Input: s = "cbbd"
Output: 2
Explanation: One possible longest palindromic subsequence is "bb".

CONCEPT & APPROACH:
The key insight is that the longest palindromic subsequence of a string is the same as
the Longest Common Subsequence (LCS) between the string and its reverse.

Why this works:
- A palindrome reads the same forwards and backwards
- If we find the LCS of s and reverse(s), we get the longest sequence that appears
  in both directions, which is exactly a palindromic subsequence

Alternative Direct Approach:
We can also solve this directly using DP where dp[i][j] represents the length of
the longest palindromic subsequence in substring s[i...j].

Recurrence Relations:
1. LCS Approach: LPS(s) = LCS(s, reverse(s))
2. Direct Approach:
   - If s[i] == s[j]: dp[i][j] = dp[i+1][j-1] + 2
   - Else: dp[i][j] = max(dp[i+1][j], dp[i][j-1])

Time Complexity: O(n²) where n is length of string
Space Complexity: O(n²) for 2D DP, can be optimized to O(n)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Approach 1: Recursive Solution (Brute Force)
    // Time: O(2^n), Space: O(n) - recursion stack
    int longestPalindromeSubseqRecursive(string s) {
        return solveRecursive(s, 0, s.length() - 1);
    }
    
private:
    int solveRecursive(string& s, int i, int j) {
        // Base case: single character or empty string
        if (i > j) return 0;
        if (i == j) return 1;
        
        // If characters match, include both and solve for inner substring
        if (s[i] == s[j]) {
            return 2 + solveRecursive(s, i + 1, j - 1);
        }
        
        // If characters don't match, try both possibilities
        return max(solveRecursive(s, i + 1, j), solveRecursive(s, i, j - 1));
    }

public:
    // Approach 2: Memoization (Top-Down DP)
    // Time: O(n²), Space: O(n²)
    int longestPalindromeSubseqMemo(string s) {
        int n = s.length();
        vector<vector<int>> memo(n, vector<int>(n, -1));
        return solveMemo(s, 0, n - 1, memo);
    }
    
private:
    int solveMemo(string& s, int i, int j, vector<vector<int>>& memo) {
        if (i > j) return 0;
        if (i == j) return 1;
        
        if (memo[i][j] != -1) return memo[i][j];
        
        if (s[i] == s[j]) {
            memo[i][j] = 2 + solveMemo(s, i + 1, j - 1, memo);
        } else {
            memo[i][j] = max(solveMemo(s, i + 1, j, memo), 
                           solveMemo(s, i, j - 1, memo));
        }
        
        return memo[i][j];
    }

public:
    // Approach 3: Tabulation (Bottom-Up DP)
    // Time: O(n²), Space: O(n²)
    int longestPalindromeSubseqTabulation(string s) {
        int n = s.length();
        vector<vector<int>> dp(n, vector<int>(n, 0));
        
        // Base case: single characters
        for (int i = 0; i < n; i++) {
            dp[i][i] = 1;
        }
        
        // Fill for substrings of length 2 to n
        for (int len = 2; len <= n; len++) {
            for (int i = 0; i <= n - len; i++) {
                int j = i + len - 1;
                
                if (s[i] == s[j]) {
                    dp[i][j] = dp[i + 1][j - 1] + 2;
                } else {
                    dp[i][j] = max(dp[i + 1][j], dp[i][j - 1]);
                }
            }
        }
        
        return dp[0][n - 1];
    }
    
    // Approach 4: Space Optimized DP
    // Time: O(n²), Space: O(n)
    int longestPalindromeSubseqOptimized(string s) {
        int n = s.length();
        vector<int> prev(n, 0), curr(n, 0);
        
        // Base case: single characters
        for (int i = 0; i < n; i++) {
            prev[i] = 1;
        }
        
        // Fill for substrings of length 2 to n
        for (int len = 2; len <= n; len++) {
            for (int i = 0; i <= n - len; i++) {
                int j = i + len - 1;
                
                if (s[i] == s[j]) {
                    if (len == 2) {
                        curr[i] = 2;
                    } else {
                        curr[i] = prev[i + 1] + 2;
                    }
                } else {
                    curr[i] = max(prev[i], curr[i + 1]);
                }
            }
            prev = curr;
        }
        
        return prev[0];
    }
    
    // Approach 5: Using LCS with Reverse String
    // Time: O(n²), Space: O(n²)
    int longestPalindromeSubseqLCS(string s) {
        string rev = s;
        reverse(rev.begin(), rev.end());
        return longestCommonSubsequence(s, rev);
    }
    
private:
    int longestCommonSubsequence(string text1, string text2) {
        int m = text1.length(), n = text2.length();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (text1[i - 1] == text2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                } else {
                    dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
                }
            }
        }
        
        return dp[m][n];
    }

public:
    // Approach 6: LCS with Space Optimization
    // Time: O(n²), Space: O(n)
    int longestPalindromeSubseqLCSOptimized(string s) {
        string rev = s;
        reverse(rev.begin(), rev.end());
        
        int n = s.length();
        vector<int> prev(n + 1, 0), curr(n + 1, 0);
        
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (s[i - 1] == rev[j - 1]) {
                    curr[j] = prev[j - 1] + 1;
                } else {
                    curr[j] = max(prev[j], curr[j - 1]);
                }
            }
            prev = curr;
        }
        
        return prev[n];
    }
    
    // Approach 7: Print Longest Palindromic Subsequence
    // Time: O(n²), Space: O(n²)
    string printLongestPalindromeSubseq(string s) {
        int n = s.length();
        vector<vector<int>> dp(n, vector<int>(n, 0));
        
        // Fill DP table
        for (int i = 0; i < n; i++) {
            dp[i][i] = 1;
        }
        
        for (int len = 2; len <= n; len++) {
            for (int i = 0; i <= n - len; i++) {
                int j = i + len - 1;
                
                if (s[i] == s[j]) {
                    dp[i][j] = dp[i + 1][j - 1] + 2;
                } else {
                    dp[i][j] = max(dp[i + 1][j], dp[i][j - 1]);
                }
            }
        }
        
        // Reconstruct the palindromic subsequence
        string result = "";
        int i = 0, j = n - 1;
        
        while (i <= j) {
            if (i == j) {
                result += s[i];
                break;
            }
            
            if (s[i] == s[j]) {
                result = s[i] + result + s[j];
                i++;
                j--;
            } else if (dp[i + 1][j] > dp[i][j - 1]) {
                i++;
            } else {
                j--;
            }
        }
        
        return result;
    }
    
    // Approach 8: Count All Longest Palindromic Subsequences
    // Time: O(n²), Space: O(n²)
    pair<int, int> countLongestPalindromeSubseq(string s) {
        int n = s.length();
        vector<vector<int>> dp(n, vector<int>(n, 0));
        vector<vector<int>> count(n, vector<int>(n, 0));
        
        // Base case: single characters
        for (int i = 0; i < n; i++) {
            dp[i][i] = 1;
            count[i][i] = 1;
        }
        
        // Fill for substrings of length 2 to n
        for (int len = 2; len <= n; len++) {
            for (int i = 0; i <= n - len; i++) {
                int j = i + len - 1;
                
                if (s[i] == s[j]) {
                    dp[i][j] = dp[i + 1][j - 1] + 2;
                    count[i][j] = count[i + 1][j - 1];
                } else {
                    dp[i][j] = max(dp[i + 1][j], dp[i][j - 1]);
                    
                    if (dp[i + 1][j] > dp[i][j - 1]) {
                        count[i][j] = count[i + 1][j];
                    } else if (dp[i + 1][j] < dp[i][j - 1]) {
                        count[i][j] = count[i][j - 1];
                    } else {
                        count[i][j] = count[i + 1][j] + count[i][j - 1];
                    }
                }
            }
        }
        
        return {dp[0][n - 1], count[0][n - 1]};
    }
};

// Test function
void testLongestPalindromeSubseq() {
    Solution sol;
    
    // Test cases
    vector<string> testCases = {
        "bbbab",      // Expected: 4 ("bbbb")
        "cbbd",       // Expected: 2 ("bb")
        "a",          // Expected: 1 ("a")
        "aa",         // Expected: 2 ("aa")
        "abc",        // Expected: 1 ("a", "b", or "c")
        "abcba",      // Expected: 5 ("abcba")
        "racecar",    // Expected: 7 ("racecar")
        "abcdcba",    // Expected: 7 ("abcdcba")
        "abcdef",     // Expected: 1
        "aabaa"       // Expected: 5 ("aabaa")
    };
    
    cout << "=== Longest Palindromic Subsequence Test Cases ===\n\n";
    
    for (int i = 0; i < testCases.size(); i++) {
        string s = testCases[i];
        
        cout << "Test Case " << (i + 1) << ": \"" << s << "\"\n";
        
        // Test all approaches
        int result1 = sol.longestPalindromeSubseqMemo(s);
        int result2 = sol.longestPalindromeSubseqTabulation(s);
        int result3 = sol.longestPalindromeSubseqOptimized(s);
        int result4 = sol.longestPalindromeSubseqLCS(s);
        int result5 = sol.longestPalindromeSubseqLCSOptimized(s);
        
        cout << "Memoization: " << result1 << "\n";
        cout << "Tabulation: " << result2 << "\n";
        cout << "Space Optimized: " << result3 << "\n";
        cout << "LCS Approach: " << result4 << "\n";
        cout << "LCS Optimized: " << result5 << "\n";
        
        // Print one LPS
        string lps = sol.printLongestPalindromeSubseq(s);
        cout << "One LPS: \"" << lps << "\"\n";
        
        // Count all LPS
        auto countResult = sol.countLongestPalindromeSubseq(s);
        cout << "Length: " << countResult.first << ", Count: " << countResult.second << "\n";
        
        cout << "---\n";
    }
}

int main() {
    testLongestPalindromeSubseq();
    return 0;
}

/*
COMPLEXITY ANALYSIS:

1. Recursive Approach:
   - Time: O(2^n) - exponential due to overlapping subproblems
   - Space: O(n) - recursion stack depth
   - Not practical for large inputs

2. Memoization:
   - Time: O(n²) - each state computed once
   - Space: O(n²) - DP table + O(n) recursion stack
   - Good for interview discussions

3. Tabulation:
   - Time: O(n²) - nested loops
   - Space: O(n²) - DP table
   - Most intuitive bottom-up approach

4. Space Optimized:
   - Time: O(n²) - same computation
   - Space: O(n) - only need previous row
   - Best space complexity for direct approach

5. LCS Approach:
   - Time: O(n²) - LCS computation
   - Space: O(n²) - LCS DP table
   - Elegant solution using known algorithm

6. LCS Optimized:
   - Time: O(n²) - same as LCS
   - Space: O(n) - space optimized LCS
   - Best overall approach

INTERVIEW INSIGHTS:
1. Start with the LCS approach - shows pattern recognition
2. Explain why LPS(s) = LCS(s, reverse(s))
3. Discuss direct DP approach for deeper understanding
4. Mention space optimization possibilities
5. Be ready to print the actual subsequence
6. Consider follow-ups like counting all LPS

KEY PATTERNS:
- Interval DP: dp[i][j] for substring s[i...j]
- String reversal technique for palindromes
- LCS as building block for string problems
- Space optimization using rolling arrays
*/
