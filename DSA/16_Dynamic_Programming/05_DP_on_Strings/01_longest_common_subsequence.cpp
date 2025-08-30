/*
    Problem: Longest Common Subsequence (DP-25)
    
    Problem Statement:
    Given two strings text1 and text2, return the length of their longest common subsequence.
    A subsequence is a sequence that can be derived from another sequence by deleting some 
    or no elements without changing the order of the remaining elements.
    
    Example 1:
    Input: text1 = "abcde", text2 = "ace"
    Output: 3
    Explanation: The longest common subsequence is "ace" and its length is 3.
    
    Example 2:
    Input: text1 = "abc", text2 = "abc"
    Output: 3
    Explanation: The longest common subsequence is "abc" and its length is 3.
    
    Example 3:
    Input: text1 = "abc", text2 = "def"
    Output: 0
    Explanation: There is no such common subsequence, so the result is 0.
    
    CONCEPT & APPROACH:
    This is the foundation problem for string DP. The key insight is:
    - If characters match: LCS(i,j) = 1 + LCS(i-1,j-1)
    - If characters don't match: LCS(i,j) = max(LCS(i-1,j), LCS(i,j-1))
    
    This problem forms the basis for many other string DP problems like:
    - Edit Distance
    - Shortest Common Supersequence
    - Minimum insertions/deletions
    
    Recurrence Relation:
    dp[i][j] = dp[i-1][j-1] + 1 if s1[i-1] == s2[j-1]
             = max(dp[i-1][j], dp[i][j-1]) otherwise
    
    Base Case:
    dp[0][j] = 0 and dp[i][0] = 0 (empty string has LCS 0 with any string)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Approach 1: Recursive Solution
    // Time Complexity: O(2^(m+n)) - exponential
    // Space Complexity: O(m+n) - recursion stack depth
    int longestCommonSubsequenceRecursive(string text1, string text2) {
        return lcsRecursiveHelper(text1, text2, text1.length(), text2.length());
    }
    
private:
    int lcsRecursiveHelper(string& s1, string& s2, int i, int j) {
        // Base case: if either string is empty
        if (i == 0 || j == 0) {
            return 0;
        }
        
        // If characters match, include this character and recurse for remaining
        if (s1[i-1] == s2[j-1]) {
            return 1 + lcsRecursiveHelper(s1, s2, i-1, j-1);
        }
        
        // If characters don't match, try both possibilities and take maximum
        return max(lcsRecursiveHelper(s1, s2, i-1, j), 
                   lcsRecursiveHelper(s1, s2, i, j-1));
    }
    
public:
    // Approach 2: Memoization (Top-Down DP)
    // Time Complexity: O(m*n) - each state computed once
    // Space Complexity: O(m*n) for memoization + O(m+n) recursion stack
    int longestCommonSubsequenceMemo(string text1, string text2) {
        int m = text1.length(), n = text2.length();
        vector<vector<int>> memo(m + 1, vector<int>(n + 1, -1));
        return lcsMemoHelper(text1, text2, m, n, memo);
    }
    
private:
    int lcsMemoHelper(string& s1, string& s2, int i, int j, vector<vector<int>>& memo) {
        // Base case
        if (i == 0 || j == 0) {
            return 0;
        }
        
        // Check if already computed
        if (memo[i][j] != -1) {
            return memo[i][j];
        }
        
        // Compute and store result
        if (s1[i-1] == s2[j-1]) {
            memo[i][j] = 1 + lcsMemoHelper(s1, s2, i-1, j-1, memo);
        } else {
            memo[i][j] = max(lcsMemoHelper(s1, s2, i-1, j, memo),
                            lcsMemoHelper(s1, s2, i, j-1, memo));
        }
        
        return memo[i][j];
    }
    
public:
    // Approach 3: 2D Tabulation (Bottom-Up DP) - Most Common
    // Time Complexity: O(m*n)
    // Space Complexity: O(m*n)
    int longestCommonSubsequence(string text1, string text2) {
        int m = text1.length(), n = text2.length();
        
        // dp[i][j] = LCS length of text1[0...i-1] and text2[0...j-1]
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        
        // Fill the DP table
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (text1[i-1] == text2[j-1]) {
                    dp[i][j] = 1 + dp[i-1][j-1];
                } else {
                    dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
                }
            }
        }
        
        return dp[m][n];
    }
    
    // Approach 4: Space Optimized 1D DP
    // Time Complexity: O(m*n)
    // Space Complexity: O(min(m,n))
    int longestCommonSubsequenceSpaceOptimized(string text1, string text2) {
        // Make text1 the shorter string for space optimization
        if (text1.length() > text2.length()) {
            swap(text1, text2);
        }
        
        int m = text1.length(), n = text2.length();
        vector<int> prev(m + 1, 0), curr(m + 1, 0);
        
        for (int j = 1; j <= n; j++) {
            for (int i = 1; i <= m; i++) {
                if (text1[i-1] == text2[j-1]) {
                    curr[i] = 1 + prev[i-1];
                } else {
                    curr[i] = max(prev[i], curr[i-1]);
                }
            }
            prev = curr;
        }
        
        return prev[m];
    }
    
    // Approach 5: Further Space Optimized (Two Arrays)
    // Time Complexity: O(m*n)
    // Space Complexity: O(2*min(m,n))
    int longestCommonSubsequenceTwoArrays(string text1, string text2) {
        if (text1.length() > text2.length()) {
            swap(text1, text2);
        }
        
        int m = text1.length(), n = text2.length();
        vector<int> prev(m + 1, 0), curr(m + 1, 0);
        
        for (int j = 1; j <= n; j++) {
            for (int i = 1; i <= m; i++) {
                if (text1[i-1] == text2[j-1]) {
                    curr[i] = 1 + prev[i-1];
                } else {
                    curr[i] = max(prev[i], curr[i-1]);
                }
            }
            prev = curr;
            fill(curr.begin(), curr.end(), 0);
        }
        
        return prev[m];
    }
    
    // Approach 6: Print LCS String
    // Time Complexity: O(m*n)
    // Space Complexity: O(m*n)
    string printLCS(string text1, string text2) {
        int m = text1.length(), n = text2.length();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        
        // Fill DP table
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (text1[i-1] == text2[j-1]) {
                    dp[i][j] = 1 + dp[i-1][j-1];
                } else {
                    dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
                }
            }
        }
        
        // Backtrack to construct LCS
        string lcs = "";
        int i = m, j = n;
        
        while (i > 0 && j > 0) {
            if (text1[i-1] == text2[j-1]) {
                lcs = text1[i-1] + lcs;
                i--;
                j--;
            } else if (dp[i-1][j] > dp[i][j-1]) {
                i--;
            } else {
                j--;
            }
        }
        
        return lcs;
    }
    
    // Approach 7: All LCS Strings
    // Time Complexity: O(m*n*2^(m+n)) in worst case
    // Space Complexity: O(m*n + output)
    vector<string> printAllLCS(string text1, string text2) {
        int m = text1.length(), n = text2.length();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        
        // Fill DP table
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (text1[i-1] == text2[j-1]) {
                    dp[i][j] = 1 + dp[i-1][j-1];
                } else {
                    dp[i][j] = max(dp[i-1][j], dp[i][j-1]);
                }
            }
        }
        
        vector<string> result;
        string current = "";
        backtrackAllLCS(text1, text2, dp, m, n, current, result);
        
        return result;
    }
    
private:
    void backtrackAllLCS(string& s1, string& s2, vector<vector<int>>& dp, 
                        int i, int j, string& current, vector<string>& result) {
        if (i == 0 || j == 0) {
            reverse(current.begin(), current.end());
            result.push_back(current);
            reverse(current.begin(), current.end());
            return;
        }
        
        if (s1[i-1] == s2[j-1]) {
            current.push_back(s1[i-1]);
            backtrackAllLCS(s1, s2, dp, i-1, j-1, current, result);
            current.pop_back();
        } else {
            if (dp[i-1][j] == dp[i][j]) {
                backtrackAllLCS(s1, s2, dp, i-1, j, current, result);
            }
            if (dp[i][j-1] == dp[i][j]) {
                backtrackAllLCS(s1, s2, dp, i, j-1, current, result);
            }
        }
    }
    
public:
    // Approach 8: LCS with K mismatches allowed
    // Time Complexity: O(m*n*k)
    // Space Complexity: O(m*n*k)
    int lcsWithKMismatches(string text1, string text2, int k) {
        int m = text1.length(), n = text2.length();
        
        // dp[i][j][mismatches] = max LCS length with at most 'mismatches' allowed
        vector<vector<vector<int>>> dp(m + 1, vector<vector<int>>(n + 1, vector<int>(k + 1, 0)));
        
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                for (int mis = 0; mis <= k; mis++) {
                    if (text1[i-1] == text2[j-1]) {
                        dp[i][j][mis] = 1 + dp[i-1][j-1][mis];
                    } else {
                        dp[i][j][mis] = max(dp[i-1][j][mis], dp[i][j-1][mis]);
                        if (mis > 0) {
                            dp[i][j][mis] = max(dp[i][j][mis], 1 + dp[i-1][j-1][mis-1]);
                        }
                    }
                }
            }
        }
        
        return dp[m][n][k];
    }
};

// Test function
void testLongestCommonSubsequence() {
    Solution sol;
    
    // Test case 1: text1 = "abcde", text2 = "ace"
    string text1_1 = "abcde", text2_1 = "ace";
    cout << "Test 1 - text1=\"" << text1_1 << "\", text2=\"" << text2_1 << "\":" << endl;
    cout << "Recursive: " << sol.longestCommonSubsequenceRecursive(text1_1, text2_1) << endl;
    cout << "Memoization: " << sol.longestCommonSubsequenceMemo(text1_1, text2_1) << endl;
    cout << "2D Tabulation: " << sol.longestCommonSubsequence(text1_1, text2_1) << endl;
    cout << "Space Optimized: " << sol.longestCommonSubsequenceSpaceOptimized(text1_1, text2_1) << endl;
    cout << "LCS String: \"" << sol.printLCS(text1_1, text2_1) << "\"" << endl;
    
    auto allLCS1 = sol.printAllLCS(text1_1, text2_1);
    cout << "All LCS: ";
    for (const string& lcs : allLCS1) {
        cout << "\"" << lcs << "\" ";
    }
    cout << endl;
    cout << "Expected: 3" << endl << endl;
    
    // Test case 2: text1 = "abc", text2 = "abc"
    string text1_2 = "abc", text2_2 = "abc";
    cout << "Test 2 - text1=\"" << text1_2 << "\", text2=\"" << text2_2 << "\":" << endl;
    cout << "2D Tabulation: " << sol.longestCommonSubsequence(text1_2, text2_2) << endl;
    cout << "LCS String: \"" << sol.printLCS(text1_2, text2_2) << "\"" << endl;
    cout << "Expected: 3" << endl << endl;
    
    // Test case 3: text1 = "abc", text2 = "def"
    string text1_3 = "abc", text2_3 = "def";
    cout << "Test 3 - text1=\"" << text1_3 << "\", text2=\"" << text2_3 << "\":" << endl;
    cout << "2D Tabulation: " << sol.longestCommonSubsequence(text1_3, text2_3) << endl;
    cout << "LCS String: \"" << sol.printLCS(text1_3, text2_3) << "\"" << endl;
    cout << "Expected: 0" << endl << endl;
    
    // Test case 4: Complex case
    string text1_4 = "AGGTAB", text2_4 = "GXTXAYB";
    cout << "Test 4 - text1=\"" << text1_4 << "\", text2=\"" << text2_4 << "\":" << endl;
    cout << "2D Tabulation: " << sol.longestCommonSubsequence(text1_4, text2_4) << endl;
    cout << "LCS String: \"" << sol.printLCS(text1_4, text2_4) << "\"" << endl;
    
    auto allLCS4 = sol.printAllLCS(text1_4, text2_4);
    cout << "All LCS: ";
    for (const string& lcs : allLCS4) {
        cout << "\"" << lcs << "\" ";
    }
    cout << endl;
    cout << "Expected: 4 (GTAB)" << endl << endl;
    
    // Test case 5: With mismatches
    string text1_5 = "abc", text2_5 = "def";
    int k = 2;
    cout << "Test 5 - LCS with " << k << " mismatches allowed:" << endl;
    cout << "text1=\"" << text1_5 << "\", text2=\"" << text2_5 << "\"" << endl;
    cout << "LCS with mismatches: " << sol.lcsWithKMismatches(text1_5, text2_5, k) << endl;
    cout << "Expected: 2" << endl << endl;
    
    // Test case 6: Edge cases
    string empty = "";
    string single = "a";
    cout << "Test 6 - Edge cases:" << endl;
    cout << "Empty vs Single: " << sol.longestCommonSubsequence(empty, single) << endl;
    cout << "Single vs Single (same): " << sol.longestCommonSubsequence(single, single) << endl;
    cout << "Single vs Single (different): " << sol.longestCommonSubsequence("a", "b") << endl;
    cout << "Expected: 0, 1, 0" << endl << endl;
}

int main() {
    testLongestCommonSubsequence();
    return 0;
}

/*
COMPLEXITY ANALYSIS:

1. Recursive Approach:
   - Time: O(2^(m+n)) - each character has 2 choices (include/exclude)
   - Space: O(m+n) - recursion stack depth
   - Not suitable for large inputs due to exponential time

2. Memoization:
   - Time: O(m*n) - each state computed once
   - Space: O(m*n) + O(m+n) - memo table + recursion stack
   - Good when not all states are visited

3. 2D Tabulation:
   - Time: O(m*n) - fill entire DP table
   - Space: O(m*n) - 2D DP table
   - Most commonly used approach in interviews

4. Space Optimized:
   - Time: O(m*n) - same computation
   - Space: O(min(m,n)) - only need previous row
   - Best space complexity for just finding length

5. Print LCS:
   - Time: O(m*n) - DP computation + O(LCS length) backtracking
   - Space: O(m*n) - DP table + O(LCS length) for result
   - Essential for problems requiring actual subsequence

6. All LCS:
   - Time: O(m*n*2^(m+n)) in worst case - exponential due to multiple paths
   - Space: O(m*n + output) - DP table + all LCS strings
   - Use only when specifically needed

7. LCS with K mismatches:
   - Time: O(m*n*k) - additional dimension for mismatches
   - Space: O(m*n*k) - 3D DP table
   - Advanced variant for approximate string matching

KEY INSIGHTS FOR INTERVIEWS:

1. **Pattern Recognition**: LCS is the foundation for many string DP problems
2. **State Definition**: dp[i][j] represents LCS of first i and j characters
3. **Recurrence**: Match → include character, No match → take maximum of two choices
4. **Space Optimization**: Can reduce from O(m*n) to O(min(m,n)) for length only
5. **Backtracking**: To print actual LCS, trace back through DP table

RELATED PROBLEMS:
- Edit Distance (Levenshtein Distance)
- Shortest Common Supersequence
- Minimum insertions/deletions to convert strings
- Longest Palindromic Subsequence (LCS with reverse)
- Distinct Subsequences

APPLICATIONS:
1. **Version Control**: Finding differences between file versions
2. **Bioinformatics**: DNA/protein sequence alignment
3. **Plagiarism Detection**: Finding common content between documents
4. **Data Compression**: Identifying repeated patterns
5. **Natural Language Processing**: Text similarity and comparison

OPTIMIZATION TECHNIQUES:
1. **Early Termination**: If one string is much shorter, optimize accordingly
2. **Memory Access**: Process shorter string as inner loop for better cache locality
3. **Parallel Processing**: Can parallelize diagonal computation
4. **Approximate Algorithms**: For very large strings, use approximate methods

COMMON MISTAKES:
1. **Index Confusion**: Remember dp[i][j] uses s1[i-1] and s2[j-1]
2. **Base Case**: Empty string has LCS 0 with any string
3. **Space Optimization**: Need to be careful about which values to store
4. **Backtracking**: Trace from dp[m][n] to dp[0][0] for correct LCS
5. **Multiple LCS**: There can be multiple LCS of same length

INTERVIEW VARIATIONS:
1. **Print LCS**: Most common follow-up question
2. **Count LCS**: How many different LCS exist?
3. **LCS of 3 strings**: Extend to 3D DP
4. **Weighted LCS**: Characters have different weights
5. **LCS with constraints**: Additional conditions on valid subsequences
*/
