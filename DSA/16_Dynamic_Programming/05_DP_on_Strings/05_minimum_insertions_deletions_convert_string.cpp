/*
Problem: Minimum Insertions/Deletions to Convert String (DP-30)
Link: https://takeuforward.org/data-structure/minimum-insertions-deletions-to-convert-string-dp-30/

Problem Statement:
Given two strings str1 and str2, return the minimum number of operations required to convert str1 to str2.
The allowed operations are:
1. Insert a character
2. Delete a character

Example 1:
Input: str1 = "heap", str2 = "pea"
Output: 3
Explanation: 
- Delete 'h' from "heap" -> "eap"
- Delete 'a' from "eap" -> "ep" 
- Insert 'a' at end -> "epa"
- Actually optimal: Delete 'h', delete second 'a', insert 'a' at end = 3 operations

Example 2:
Input: str1 = "geeksforgeeks", str2 = "geeks"
Output: 8
Explanation: Delete 8 characters from str1 to get str2

CONCEPT & APPROACH:
The key insight is that we need to find the Longest Common Subsequence (LCS) between
the two strings. The minimum operations required will be:
- Deletions from str1: len(str1) - LCS(str1, str2)
- Insertions to str1: len(str2) - LCS(str1, str2)
- Total operations: len(str1) + len(str2) - 2 * LCS(str1, str2)

Why this works:
- LCS gives us the maximum characters that are common and in order
- Characters in str1 not in LCS need to be deleted
- Characters in str2 not in LCS need to be inserted
- This gives us the minimum total operations

Alternative approaches:
1. LCS based: operations = m + n - 2 * LCS(str1, str2)
2. Direct DP: dp[i][j] = min operations to convert str1[0...i-1] to str2[0...j-1]

Recurrence Relations:
1. LCS based: Use LCS, then calculate operations
2. Direct approach:
   - dp[i][0] = i (delete all i characters)
   - dp[0][j] = j (insert all j characters)
   - If str1[i-1] == str2[j-1]: dp[i][j] = dp[i-1][j-1]
   - Else: dp[i][j] = 1 + min(dp[i-1][j], dp[i][j-1])

Time Complexity: O(m*n) where m, n are lengths of strings
Space Complexity: O(m*n) for 2D DP, can be optimized to O(min(m,n))
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Approach 1: Using LCS (Most Intuitive)
    // Time: O(m*n), Space: O(m*n)
    int minOperationsLCS(string str1, string str2) {
        int m = str1.length(), n = str2.length();
        int lcs = longestCommonSubsequence(str1, str2);
        
        int deletions = m - lcs;
        int insertions = n - lcs;
        
        return deletions + insertions;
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
    // Approach 2: Direct DP approach
    // Time: O(m*n), Space: O(m*n)
    int minOperationsDirect(string str1, string str2) {
        int m = str1.length(), n = str2.length();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        
        // Base cases
        for (int i = 0; i <= m; i++) {
            dp[i][0] = i; // Delete all characters from str1
        }
        for (int j = 0; j <= n; j++) {
            dp[0][j] = j; // Insert all characters to make str2
        }
        
        // Fill the DP table
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (str1[i - 1] == str2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1]; // No operation needed
                } else {
                    dp[i][j] = 1 + min(dp[i - 1][j],    // Delete from str1
                                      dp[i][j - 1]);     // Insert to str1
                }
            }
        }
        
        return dp[m][n];
    }
    
    // Approach 3: Space Optimized LCS
    // Time: O(m*n), Space: O(min(m,n))
    int minOperationsOptimized(string str1, string str2) {
        int m = str1.length(), n = str2.length();
        
        // Make str1 the shorter string for space optimization
        if (m > n) {
            swap(str1, str2);
            swap(m, n);
        }
        
        vector<int> prev(m + 1, 0), curr(m + 1, 0);
        
        // Calculate LCS with space optimization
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
        return (str1.length() + str2.length()) - 2 * lcs;
    }
    
    // Approach 4: Recursive with Memoization
    // Time: O(m*n), Space: O(m*n)
    int minOperationsMemo(string str1, string str2) {
        int m = str1.length(), n = str2.length();
        vector<vector<int>> memo(m, vector<int>(n, -1));
        return solveMemo(str1, str2, m - 1, n - 1, memo);
    }
    
private:
    int solveMemo(string& str1, string& str2, int i, int j, vector<vector<int>>& memo) {
        // Base cases
        if (i < 0) return j + 1; // Insert all remaining characters of str2
        if (j < 0) return i + 1; // Delete all remaining characters of str1
        
        if (memo[i][j] != -1) return memo[i][j];
        
        if (str1[i] == str2[j]) {
            memo[i][j] = solveMemo(str1, str2, i - 1, j - 1, memo);
        } else {
            int deleteOp = 1 + solveMemo(str1, str2, i - 1, j, memo);
            int insertOp = 1 + solveMemo(str1, str2, i, j - 1, memo);
            memo[i][j] = min(deleteOp, insertOp);
        }
        
        return memo[i][j];
    }

public:
    // Approach 5: Print the sequence of operations
    // Time: O(m*n), Space: O(m*n)
    vector<string> printOperations(string str1, string str2) {
        int m = str1.length(), n = str2.length();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        
        // Fill base cases
        for (int i = 0; i <= m; i++) dp[i][0] = i;
        for (int j = 0; j <= n; j++) dp[0][j] = j;
        
        // Fill DP table
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (str1[i - 1] == str2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];
                } else {
                    dp[i][j] = 1 + min(dp[i - 1][j], dp[i][j - 1]);
                }
            }
        }
        
        // Reconstruct operations
        vector<string> operations;
        int i = m, j = n;
        
        while (i > 0 || j > 0) {
            if (i > 0 && j > 0 && str1[i - 1] == str2[j - 1]) {
                // Characters match, no operation needed
                i--;
                j--;
            } else if (i > 0 && (j == 0 || dp[i - 1][j] < dp[i][j - 1])) {
                // Delete operation
                operations.push_back("Delete '" + string(1, str1[i - 1]) + "' at position " + to_string(i - 1));
                i--;
            } else {
                // Insert operation
                operations.push_back("Insert '" + string(1, str2[j - 1]) + "' at position " + to_string(i));
                j--;
            }
        }
        
        reverse(operations.begin(), operations.end());
        return operations;
    }
    
    // Approach 6: Count specific operations
    // Time: O(m*n), Space: O(m*n)
    pair<int, int> countOperations(string str1, string str2) {
        int m = str1.length(), n = str2.length();
        int lcs = longestCommonSubsequence(str1, str2);
        
        int deletions = m - lcs;
        int insertions = n - lcs;
        
        return {deletions, insertions};
    }
    
    // Approach 7: Minimum operations with different costs
    // Time: O(m*n), Space: O(m*n)
    int minOperationsWithCost(string str1, string str2, int deleteCost, int insertCost) {
        int m = str1.length(), n = str2.length();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));
        
        // Base cases with costs
        for (int i = 0; i <= m; i++) {
            dp[i][0] = i * deleteCost;
        }
        for (int j = 0; j <= n; j++) {
            dp[0][j] = j * insertCost;
        }
        
        // Fill DP table
        for (int i = 1; i <= m; i++) {
            for (int j = 1; j <= n; j++) {
                if (str1[i - 1] == str2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1];
                } else {
                    dp[i][j] = min(dp[i - 1][j] + deleteCost,
                                 dp[i][j - 1] + insertCost);
                }
            }
        }
        
        return dp[m][n];
    }
    
    // Approach 8: Find one possible result string
    // Time: O(m*n), Space: O(m*n)
    string getResultString(string str1, string str2) {
        // The result string after minimum operations is str2
        // But let's show the LCS approach
        string lcs = getLCS(str1, str2);
        return str2; // After minimum operations, str1 becomes str2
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
};

// Test function
void testMinOperations() {
    Solution sol;
    
    // Test cases
    vector<pair<string, string>> testCases = {
        {"heap", "pea"},           // Expected: 3
        {"geeksforgeeks", "geeks"}, // Expected: 8
        {"abc", "def"},            // Expected: 6
        {"abc", "abc"},            // Expected: 0
        {"", "abc"},               // Expected: 3
        {"abc", ""},               // Expected: 3
        {"intention", "execution"}, // Expected: 8
        {"horse", "ros"},          // Expected: 4
        {"abcd", "acbd"},          // Expected: 2
        {"sunday", "saturday"}     // Expected: 3
    };
    
    cout << "=== Minimum Insertions/Deletions to Convert String Test Cases ===\n\n";
    
    for (int i = 0; i < testCases.size(); i++) {
        string str1 = testCases[i].first;
        string str2 = testCases[i].second;
        
        cout << "Test Case " << (i + 1) << ": \"" << str1 << "\" -> \"" << str2 << "\"\n";
        
        // Test all approaches
        int result1 = sol.minOperationsLCS(str1, str2);
        int result2 = sol.minOperationsDirect(str1, str2);
        int result3 = sol.minOperationsOptimized(str1, str2);
        int result4 = sol.minOperationsMemo(str1, str2);
        
        cout << "LCS Approach: " << result1 << "\n";
        cout << "Direct DP: " << result2 << "\n";
        cout << "Space Optimized: " << result3 << "\n";
        cout << "Memoization: " << result4 << "\n";
        
        // Count specific operations
        auto opCount = sol.countOperations(str1, str2);
        cout << "Deletions: " << opCount.first << ", Insertions: " << opCount.second << "\n";
        
        // Print operations sequence
        auto operations = sol.printOperations(str1, str2);
        cout << "Operations sequence:\n";
        for (const string& op : operations) {
            cout << "  " << op << "\n";
        }
        
        // Test with different costs
        int costResult = sol.minOperationsWithCost(str1, str2, 2, 3);
        cout << "With costs (del=2, ins=3): " << costResult << "\n";
        
        cout << "---\n";
    }
}

int main() {
    testMinOperations();
    return 0;
}

/*
COMPLEXITY ANALYSIS:

1. LCS Approach:
   - Time: O(m*n) - computing LCS
   - Space: O(m*n) - DP table for LCS
   - Most intuitive and shows pattern recognition

2. Direct DP:
   - Time: O(m*n) - filling DP table
   - Space: O(m*n) - DP table
   - Direct solution without LCS computation

3. Space Optimized:
   - Time: O(m*n) - same computation
   - Space: O(min(m,n)) - optimized space
   - Best space complexity

4. Memoization:
   - Time: O(m*n) - each state computed once
   - Space: O(m*n) - memo table + recursion stack
   - Top-down approach

INTERVIEW INSIGHTS:
1. Start with LCS insight: operations = m + n - 2*LCS
2. Explain why this works (common characters don't need operations)
3. Show direct DP approach for comparison
4. Discuss space optimization possibilities
5. Be ready to print the sequence of operations
6. Consider variations (different costs, specific constraints)

KEY PATTERNS:
- LCS as foundation for string transformation problems
- Edit distance variations (this is insert/delete only)
- Space optimization using rolling arrays
- Reconstruction of optimal solution path
- Cost-based variations of basic problems

FOLLOW-UP QUESTIONS:
1. What if we can also replace characters? (Edit Distance)
2. What if operations have different costs?
3. How to find the lexicographically smallest result?
4. What if we want to minimize specific type of operations?
5. How to handle case-sensitive vs case-insensitive?

EDGE CASES:
- Empty strings (one or both)
- Identical strings (0 operations)
- Completely different strings (m + n operations)
- One string is subsequence of another
- Very long strings (space optimization important)

RELATED PROBLEMS:
- Edit Distance (DP-33) - adds replace operation
- Longest Common Subsequence (DP-26)
- Shortest Common Supersequence (DP-31)
*/
