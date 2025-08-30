/*
Problem: Minimum insertions to make string palindrome (DP-29)
Link: https://takeuforward.org/data-structure/minimum-insertions-to-make-string-palindrome-dp-29/

Problem Statement:
Given a string s, return the minimum number of characters you need to insert to make s a palindrome.

Example 1:
Input: s = "abcda"
Output: 2
Explanation: Insert 'dc' at the beginning to get "dcabcda" which is a palindrome.

Example 2:
Input: s = "ab"
Output: 1
Explanation: Insert 'b' at the beginning or 'a' at the end to get "bab" or "aba".

CONCEPT & APPROACH:
The key insight is that to make a string palindrome with minimum insertions, we need to
find the longest palindromic subsequence (LPS) in the string. The minimum insertions
required will be: n - LPS(s)

Why this works:
- A palindrome reads the same forwards and backwards
- The LPS gives us the maximum characters we can keep without inserting anything
- The remaining characters (n - LPS) need to be "mirrored" by insertions

Alternative approaches:
1. LPS approach: min_insertions = n - LPS(s)
2. LCS approach: min_insertions = n - LCS(s, reverse(s))
3. Direct DP: dp[i][j] = min insertions to make s[i...j] palindrome

Recurrence Relations:
1. LPS based: Use LPS algorithm, then return n - LPS
2. Direct approach:
   - If s[i] == s[j]: dp[i][j] = dp[i+1][j-1]
   - Else: dp[i][j] = 1 + min(dp[i+1][j], dp[i][j-1])

Time Complexity: O(n²) where n is length of string
Space Complexity: O(n²) for 2D DP, can be optimized to O(n)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Approach 1: Using Longest Palindromic Subsequence
    // Time: O(n²), Space: O(n²)
    int minInsertionsLPS(string s) {
        int n = s.length();
        int lps = longestPalindromeSubseq(s);
        return n - lps;
    }
    
private:
    int longestPalindromeSubseq(string s) {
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

public:
    // Approach 2: Using LCS with reverse string
    // Time: O(n²), Space: O(n²)
    int minInsertionsLCS(string s) {
        int n = s.length();
        string rev = s;
        reverse(rev.begin(), rev.end());
        int lcs = longestCommonSubsequence(s, rev);
        return n - lcs;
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
    // Approach 3: Direct DP approach
    // Time: O(n²), Space: O(n²)
    int minInsertionsDirect(string s) {
        int n = s.length();
        vector<vector<int>> dp(n, vector<int>(n, 0));
        
        // Fill for substrings of length 2 to n
        for (int len = 2; len <= n; len++) {
            for (int i = 0; i <= n - len; i++) {
                int j = i + len - 1;
                
                if (s[i] == s[j]) {
                    dp[i][j] = dp[i + 1][j - 1];
                } else {
                    dp[i][j] = 1 + min(dp[i + 1][j], dp[i][j - 1]);
                }
            }
        }
        
        return dp[0][n - 1];
    }
    
    // Approach 4: Space Optimized LPS
    // Time: O(n²), Space: O(n)
    int minInsertionsOptimized(string s) {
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
        
        return n - prev[0];
    }
    
    // Approach 5: Recursive with Memoization
    // Time: O(n²), Space: O(n²)
    int minInsertionsMemo(string s) {
        int n = s.length();
        vector<vector<int>> memo(n, vector<int>(n, -1));
        return solveMemo(s, 0, n - 1, memo);
    }
    
private:
    int solveMemo(string& s, int i, int j, vector<vector<int>>& memo) {
        if (i >= j) return 0;
        
        if (memo[i][j] != -1) return memo[i][j];
        
        if (s[i] == s[j]) {
            memo[i][j] = solveMemo(s, i + 1, j - 1, memo);
        } else {
            memo[i][j] = 1 + min(solveMemo(s, i + 1, j, memo), 
                                solveMemo(s, i, j - 1, memo));
        }
        
        return memo[i][j];
    }

public:
    // Approach 6: Print the palindrome after insertions
    // Time: O(n²), Space: O(n²)
    string constructPalindrome(string s) {
        int n = s.length();
        vector<vector<int>> dp(n, vector<int>(n, 0));
        
        // Fill DP table for minimum insertions
        for (int len = 2; len <= n; len++) {
            for (int i = 0; i <= n - len; i++) {
                int j = i + len - 1;
                
                if (s[i] == s[j]) {
                    dp[i][j] = dp[i + 1][j - 1];
                } else {
                    dp[i][j] = 1 + min(dp[i + 1][j], dp[i][j - 1]);
                }
            }
        }
        
        // Reconstruct the palindrome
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
            } else if (dp[i + 1][j] < dp[i][j - 1]) {
                // Insert s[i] at the end
                result = s[i] + result + s[i];
                i++;
            } else {
                // Insert s[j] at the beginning
                result = s[j] + result + s[j];
                j--;
            }
        }
        
        return result;
    }
    
    // Approach 7: Count minimum insertions at specific positions
    // Time: O(n²), Space: O(n²)
    pair<int, int> minInsertionsAtEnds(string s) {
        int n = s.length();
        
        // Check insertions needed at beginning
        int insertAtBegin = 0;
        int left = 0, right = n - 1;
        
        while (left < right) {
            if (s[left] == s[right]) {
                left++;
                right--;
            } else {
                insertAtBegin++;
                right--;
            }
        }
        
        // Check insertions needed at end
        int insertAtEnd = 0;
        left = 0;
        right = n - 1;
        
        while (left < right) {
            if (s[left] == s[right]) {
                left++;
                right--;
            } else {
                insertAtEnd++;
                left++;
            }
        }
        
        return {insertAtBegin, insertAtEnd};
    }
    
    // Approach 8: Minimum insertions with character frequency optimization
    // Time: O(n²), Space: O(n²)
    int minInsertionsWithFreq(string s) {
        int n = s.length();
        
        // Count character frequencies
        vector<int> freq(26, 0);
        for (char c : s) {
            freq[c - 'a']++;
        }
        
        // Count odd frequency characters
        int oddCount = 0;
        for (int f : freq) {
            if (f % 2 == 1) oddCount++;
        }
        
        // If more than one character has odd frequency,
        // we need insertions to balance them
        if (oddCount <= 1) return 0;
        
        // Use LPS approach for general case
        return minInsertionsLPS(s);
    }
};

// Test function
void testMinInsertions() {
    Solution sol;
    
    // Test cases
    vector<string> testCases = {
        "abcda",      // Expected: 2
        "ab",         // Expected: 1
        "aa",         // Expected: 0
        "abc",        // Expected: 2
        "racecar",    // Expected: 0 (already palindrome)
        "abcd",       // Expected: 3
        "abcde",      // Expected: 4
        "aab",        // Expected: 1
        "abca",       // Expected: 1
        "abcba"       // Expected: 0 (already palindrome)
    };
    
    cout << "=== Minimum Insertions to Make Palindrome Test Cases ===\n\n";
    
    for (int i = 0; i < testCases.size(); i++) {
        string s = testCases[i];
        
        cout << "Test Case " << (i + 1) << ": \"" << s << "\"\n";
        
        // Test all approaches
        int result1 = sol.minInsertionsLPS(s);
        int result2 = sol.minInsertionsLCS(s);
        int result3 = sol.minInsertionsDirect(s);
        int result4 = sol.minInsertionsOptimized(s);
        int result5 = sol.minInsertionsMemo(s);
        
        cout << "LPS Approach: " << result1 << "\n";
        cout << "LCS Approach: " << result2 << "\n";
        cout << "Direct DP: " << result3 << "\n";
        cout << "Space Optimized: " << result4 << "\n";
        cout << "Memoization: " << result5 << "\n";
        
        // Construct palindrome
        string palindrome = sol.constructPalindrome(s);
        cout << "Constructed Palindrome: \"" << palindrome << "\"\n";
        
        // Check insertions at ends
        auto endInsertions = sol.minInsertionsAtEnds(s);
        cout << "Insert at begin: " << endInsertions.first 
             << ", Insert at end: " << endInsertions.second << "\n";
        
        // Frequency based check
        int freqResult = sol.minInsertionsWithFreq(s);
        cout << "Frequency optimized: " << freqResult << "\n";
        
        cout << "---\n";
    }
}

int main() {
    testMinInsertions();
    return 0;
}

/*
COMPLEXITY ANALYSIS:

1. LPS Approach:
   - Time: O(n²) - computing LPS
   - Space: O(n²) - DP table for LPS
   - Most intuitive approach

2. LCS Approach:
   - Time: O(n²) - computing LCS
   - Space: O(n²) - DP table for LCS
   - Shows connection to LCS problem

3. Direct DP:
   - Time: O(n²) - filling DP table
   - Space: O(n²) - DP table
   - Direct solution without LPS

4. Space Optimized:
   - Time: O(n²) - same computation
   - Space: O(n) - optimized space
   - Best space complexity

5. Memoization:
   - Time: O(n²) - each state computed once
   - Space: O(n²) - memo table + recursion stack
   - Top-down approach

INTERVIEW INSIGHTS:
1. Start with the insight: min_insertions = n - LPS
2. Explain why this works (palindrome property)
3. Show connection to LCS problem
4. Discuss direct DP approach
5. Mention space optimization
6. Be ready to construct the actual palindrome
7. Consider edge cases (already palindrome, single char)

KEY PATTERNS:
- Palindrome problems often relate to LPS/LCS
- String reversal technique
- Interval DP for substring problems
- Space optimization using rolling arrays
- Reconstruction of optimal solution

FOLLOW-UP QUESTIONS:
1. What if we can only insert at the beginning?
2. What if we can only insert at the end?
3. What if insertions have different costs?
4. How to find all possible palindromes with min insertions?
5. What if we want the lexicographically smallest palindrome?

EDGE CASES:
- Empty string: 0 insertions
- Single character: 0 insertions
- Already palindrome: 0 insertions
- All different characters: n-1 insertions
- String with repeated characters
*/
