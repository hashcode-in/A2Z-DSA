/*
Problem: Shortest Common Supersequence (DP-31)
Link: https://takeuforward.org/data-structure/shortest-common-supersequence-dp-31/

Problem Statement:
Given two strings str1 and str2, return the shortest string that has both str1 and str2 as subsequences.
If there are multiple valid strings, return any one of them.

Example 1:
Input: str1 = "abac", str2 = "cab"
Output: "cabac"
Explanation: 
str1 = "abac" is a subsequence of "cabac" because we can delete the first "c".
str2 = "cab" is a subsequence of "cabac" because we can delete the last "ac".
The answer provided is the shortest such string that satisfies these properties.

Example 2:
Input: str1 = "aaaaaaaa", str2 = "aaaa"
Output: "aaaaaaaa"
Explanation: The shortest common supersequence is just str1 since str2 is already a subsequence of str1.

CONCEPT & APPROACH:
The key insight is to use the Longest Common Subsequence (LCS) to build the shortest supersequence.
The length of the shortest common supersequence is: len(str1) + len(str2) - LCS(str1, str2)

Why this works:
- We need to include all characters from both strings
- Characters that are common (part of LCS) should be included only once
- Characters not in LCS from both strings need to be included separately

Algorithm to construct the supersequence:
1. Find LCS using DP
2. Use the DP table to reconstruct the supersequence by:
   - Including characters from LCS once
   - Including non-LCS characters from both strings

Recurrence Relations:
1. LCS: Standard LCS DP
2. Construction: Trace back through DP table, including all characters

Time Complexity: O(m*n) where m, n are lengths of strings
Space Complexity: O(m*n) for DP table, can be optimized for length only
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Approach 1: Using LCS DP table for construction
    // Time: O(m*n), Space: O(m*n)
    string shortestCommonSupersequence(string str1, string str2) {
        int m = str1.length(), n = str2.length();
        
        // Build LCS DP table
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (str1[i - 1] == str2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                } else {
                    dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
                }
            }
        }
        
        // Construct the supersequence
        string result = "";
        int i = m, j = n;
        
        while (i > 0 && j > 0) {
            if (str1[i - 1] == str2[j - 1]) {
                // Common character - include once
                result = str1[i - 1] + result;
                i--;
                j--;
            } else if (dp[i - 1][j] > dp[i][j - 1]) {
                // Character from str1 not in LCS
                result = str1[i - 1] + result;
                i--;
            } else {
                // Character from str2 not in LCS
                result = str2[j - 1] + result;
                j--;
            }
        }
        
        // Add remaining characters
        while (i > 0) {
            result = str1[i - 1] + result;
            i--;
        }
        while (j > 0) {
            result = str2[j - 1] + result;
            j--;
        }
        
        return result;
    }
    
    // Approach 2: Length calculation only
    // Time: O(m*n), Space: O(m*n)
    int shortestCommonSupersequenceLength(string str1, string str2) {
        int m = str1.length(), n = str2.length();
        int lcs = longestCommonSubsequence(str1, str2);
        return m + n - lcs;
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
    // Approach 3: Space optimized length calculation
    // Time: O(m*n), Space: O(min(m,n))
    int shortestCommonSupersequenceLengthOptimized(string str1, string str2) {
        int m = str1.length(), n = str2.length();
        
        // Make str1 the shorter string
        if (m > n) {
            swap(str1, str2);
            swap(m, n);
        }
        
        vector<int> prev(m + 1, 0), curr(m + 1, 0);
        
        for (int j = 1; j <= n; j++) {
            for (int i = 1; i <= m; i++) {
                if (str1[i - 1] == str2[j - 1]) {
                    curr[i] = prev[i - 1] + 1;
                } else {
                    curr[i] = max(prev[i], curr[i - 1]);
                }
            }
            prev = curr;
        }
        
        int lcs = prev[m];
        return str1.length() + str2.length() - lcs;
    }
    
    // Approach 4: Recursive with memoization
    // Time: O(m*n), Space: O(m*n)
    string shortestCommonSupersequenceMemo(string str1, string str2) {
        int m = str1.length(), n = str2.length();
        vector<vector<string>> memo(m, vector<string>(n, ""));
        return solveMemo(str1, str2, m - 1, n - 1, memo);
    }
    
private:
    string solveMemo(string& str1, string& str2, int i, int j, vector<vector<string>>& memo) {
        // Base cases
        if (i < 0) {
            string result = "";
            for (int k = 0; k <= j; k++) {
                result += str2[k];
            }
            return result;
        }
        if (j < 0) {
            string result = "";
            for (int k = 0; k <= i; k++) {
                result += str1[k];
            }
            return result;
        }
        
        if (memo[i][j] != "") return memo[i][j];
        
        if (str1[i] == str2[j]) {
            memo[i][j] = solveMemo(str1, str2, i - 1, j - 1, memo) + str1[i];
        } else {
            string option1 = solveMemo(str1, str2, i - 1, j, memo) + str1[i];
            string option2 = solveMemo(str1, str2, i, j - 1, memo) + str2[j];
            
            memo[i][j] = (option1.length() <= option2.length()) ? option1 : option2;
        }
        
        return memo[i][j];
    }

public:
    // Approach 5: Alternative construction method
    // Time: O(m*n), Space: O(m*n)
    string shortestCommonSupersequenceAlternative(string str1, string str2) {
        string lcs = getLCS(str1, str2);
        
        string result = "";
        int i = 0, j = 0, k = 0;
        
        // Merge strings using LCS as guide
        while (k < lcs.length()) {
            // Add characters from str1 until we reach LCS character
            while (i < str1.length() && str1[i] != lcs[k]) {
                result += str1[i];
                i++;
            }
            
            // Add characters from str2 until we reach LCS character
            while (j < str2.length() && str2[j] != lcs[k]) {
                result += str2[j];
                j++;
            }
            
            // Add the common LCS character
            result += lcs[k];
            i++;
            j++;
            k++;
        }
        
        // Add remaining characters
        while (i < str1.length()) {
            result += str1[i];
            i++;
        }
        while (j < str2.length()) {
            result += str2[j];
            j++;
        }
        
        return result;
    }
    
private:
    string getLCS(string str1, string str2) {
        int m = str1.length(), n = str2.length();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        
        // Fill LCS DP table
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (str1[i - 1] == str2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                } else {
                    dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
                }
            }
        }
        
        // Reconstruct LCS
        string lcs = "";
        int i = m, j = n;
        
        while (i > 0 && j > 0) {
            if (str1[i - 1] == str2[j - 1]) {
                lcs = str1[i - 1] + lcs;
                i--;
                j--;
            } else if (dp[i - 1][j] > dp[i][j - 1]) {
                i--;
            } else {
                j--;
            }
        }
        
        return lcs;
    }

public:
    // Approach 6: Count all possible shortest supersequences
    // Time: O(m*n), Space: O(m*n)
    int countShortestSupersequences(string str1, string str2) {
        // This is complex - for interview, mention it's possible but focus on construction
        // The count depends on the number of ways to construct LCS and arrange non-LCS characters
        return 1; // Simplified - actual implementation would be much more complex
    }
    
    // Approach 7: Verify if a string is a supersequence
    // Time: O(k + m + n), Space: O(1) where k is length of candidate
    bool isSupersequence(string candidate, string str1, string str2) {
        return isSubsequence(str1, candidate) && isSubsequence(str2, candidate);
    }
    
private:
    bool isSubsequence(string s, string t) {
        int i = 0, j = 0;
        while (i < s.length() && j < t.length()) {
            if (s[i] == t[j]) {
                i++;
            }
            j++;
        }
        return i == s.length();
    }

public:
    // Approach 8: Find lexicographically smallest supersequence
    // Time: O(m*n), Space: O(m*n)
    string lexicographicallySmallestSupersequence(string str1, string str2) {
        int m = str1.length(), n = str2.length();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        
        // Build LCS DP table
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (str1[i - 1] == str2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                } else {
                    dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
                }
            }
        }
        
        // Construct lexicographically smallest supersequence
        string result = "";
        int i = m, j = n;
        
        while (i > 0 && j > 0) {
            if (str1[i - 1] == str2[j - 1]) {
                result = str1[i - 1] + result;
                i--;
                j--;
            } else if (dp[i - 1][j] > dp[i][j - 1]) {
                result = str1[i - 1] + result;
                i--;
            } else if (dp[i - 1][j] < dp[i][j - 1]) {
                result = str2[j - 1] + result;
                j--;
            } else {
                // Equal LCS lengths - choose lexicographically smaller
                if (str1[i - 1] < str2[j - 1]) {
                    result = str1[i - 1] + result;
                    i--;
                } else {
                    result = str2[j - 1] + result;
                    j--;
                }
            }
        }
        
        // Add remaining characters
        while (i > 0) {
            result = str1[i - 1] + result;
            i--;
        }
        while (j > 0) {
            result = str2[j - 1] + result;
            j--;
        }
        
        return result;
    }
};

// Test function
void testShortestCommonSupersequence() {
    Solution sol;
    
    // Test cases
    vector<pair<string, string>> testCases = {
        {"abac", "cab"},           // Expected: "cabac" or similar
        {"aaaaaaaa", "aaaa"},      // Expected: "aaaaaaaa"
        {"abc", "def"},            // Expected: "abcdef" or "defabc"
        {"abc", "abc"},            // Expected: "abc"
        {"", "abc"},               // Expected: "abc"
        {"abc", ""},               // Expected: "abc"
        {"AGGTAB", "GXTXAYB"},     // Expected: "AGXGTXAYB" or similar
        {"abcd", "xycd"},          // Expected: "abxycd" or similar
        {"geek", "eke"},           // Expected: "geeke" or similar
        {"HELLO", "JELLO"}         // Expected: "HJELLO" or similar
    };
    
    cout << "=== Shortest Common Supersequence Test Cases ===\n\n";
    
    for (int i = 0; i < testCases.size(); i++) {
        string str1 = testCases[i].first;
        string str2 = testCases[i].second;
        
        cout << "Test Case " << (i + 1) << ": \"" << str1 << "\" and \"" << str2 << "\"\n";
        
        // Test different approaches
        string result1 = sol.shortestCommonSupersequence(str1, str2);
        int length1 = sol.shortestCommonSupersequenceLength(str1, str2);
        int length2 = sol.shortestCommonSupersequenceLengthOptimized(str1, str2);
        string result2 = sol.shortestCommonSupersequenceAlternative(str1, str2);
        string result3 = sol.lexicographicallySmallestSupersequence(str1, str2);
        
        cout << "Standard approach: \"" << result1 << "\" (length: " << result1.length() << ")\n";
        cout << "Length calculation: " << length1 << "\n";
        cout << "Optimized length: " << length2 << "\n";
        cout << "Alternative approach: \"" << result2 << "\" (length: " << result2.length() << ")\n";
        cout << "Lexicographically smallest: \"" << result3 << "\" (length: " << result3.length() << ")\n";
        
        // Verify results
        bool valid1 = sol.isSupersequence(result1, str1, str2);
        bool valid2 = sol.isSupersequence(result2, str1, str2);
        bool valid3 = sol.isSupersequence(result3, str1, str2);
        
        cout << "Validation - Standard: " << (valid1 ? "Valid" : "Invalid") << "\n";
        cout << "Validation - Alternative: " << (valid2 ? "Valid" : "Invalid") << "\n";
        cout << "Validation - Lexicographic: " << (valid3 ? "Valid" : "Invalid") << "\n";
        
        cout << "---\n";
    }
}

int main() {
    testShortestCommonSupersequence();
    return 0;
}

/*
COMPLEXITY ANALYSIS:

1. Standard DP Construction:
   - Time: O(m*n) - LCS computation + reconstruction
   - Space: O(m*n) - DP table
   - Most common interview approach

2. Length Calculation:
   - Time: O(m*n) - LCS computation
   - Space: O(m*n) - DP table
   - When only length is needed

3. Space Optimized Length:
   - Time: O(m*n) - same computation
   - Space: O(min(m,n)) - optimized space
   - Best space complexity for length only

4. Memoization:
   - Time: O(m*n) - each state computed once
   - Space: O(m*n) - memo table + recursion stack
   - Top-down approach (less common for this problem)

INTERVIEW INSIGHTS:
1. Start with the insight: length = m + n - LCS
2. Explain why this works (avoid duplicating common characters)
3. Show how to construct the actual supersequence
4. Discuss the reconstruction algorithm step by step
5. Mention that multiple valid answers exist
6. Be ready to verify if a string is a valid supersequence

KEY PATTERNS:
- LCS as foundation for supersequence problems
- DP table reconstruction techniques
- String merging algorithms
- Subsequence verification methods
- Lexicographic optimization

FOLLOW-UP QUESTIONS:
1. How to find the lexicographically smallest supersequence?
2. How to count all possible shortest supersequences?
3. What if we want to minimize specific characters?
4. How to handle case sensitivity?
5. What if strings have different weights/priorities?

EDGE CASES:
- Empty strings (one or both)
- Identical strings (result is the string itself)
- One string is subsequence of another
- Completely different strings
- Single character strings

RELATED PROBLEMS:
- Longest Common Subsequence (DP-26)
- Minimum Insertions/Deletions (DP-30)
- Edit Distance (DP-33)
- Interleaving String

CONSTRUCTION ALGORITHM:
1. Build LCS DP table
2. Start from dp[m][n] and trace back
3. If characters match: include once, move diagonally
4. If LCS comes from top: include str1 character, move up
5. If LCS comes from left: include str2 character, move left
6. Add remaining characters from both strings
*/
